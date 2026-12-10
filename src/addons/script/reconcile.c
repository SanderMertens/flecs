/**
 * @file addons/script/reconcile.c
 * @brief Update the entities of a managed script in place from a diff of its
 * old and new code.
 */

#include "flecs.h"

#ifdef FLECS_SCRIPT

#include "script.h"

typedef struct flecs_reconcile_block_t {
    const ecs_script_entity_t *node;
    const ecs_script_scope_t *scope;
    int32_t index;
    int32_t parent;
    char *key;
    int32_t match;
    bool dup;
    bool changed;
    bool reshaped;
    ecs_entity_t entity;
} flecs_reconcile_block_t;

typedef struct flecs_reconcile_keep_t {
    ecs_entity_t entity;
    ecs_id_t id;
} flecs_reconcile_keep_t;

typedef struct flecs_reconcile_detached_t {
    ecs_entity_t entity;
    char *name;
} flecs_reconcile_detached_t;

struct ecs_script_reconcile_t {
    ecs_world_t *world;
    ecs_entity_t script;
    ecs_script_impl_t *prev;
    ecs_script_impl_t *next;
    ecs_vec_t old_blocks;
    ecs_vec_t new_blocks;
    ecs_map_t kept;
    ecs_map_t changed;
    ecs_map_t reshaped;
    ecs_map_t resync;
    ecs_map_t values;
    ecs_map_t old_nodes;
    ecs_map_t new_nodes;
    ecs_map_t keep;
    ecs_vec_t keeps;
    ecs_vec_t entered;
    ecs_map_t entered_set;
    ecs_vec_t deleting;
    ecs_map_t deleting_set;
    ecs_vec_t detached;
    ecs_vec_t added;
    ecs_script_reconcile_t *outer;
    bool reset;
    bool committed;
};

static bool flecs_reconcile_text_eq(
    const char *a,
    const char *a_end,
    const char *b,
    const char *b_end)
{
    if (!a || !b || !a_end || !b_end || a_end < a || b_end < b) {
        return false;
    }

    ecs_size_t len = flecs_ito(ecs_size_t, a_end - a);
    if (len != flecs_ito(ecs_size_t, b_end - b)) {
        return false;
    }

    return !ecs_os_memcmp(a, b, len);
}

static bool flecs_reconcile_node_eq(
    const ecs_script_node_t *a,
    const ecs_script_node_t *b)
{
    return a->kind == b->kind &&
        flecs_reconcile_text_eq(a->pos, a->end, b->pos, b->end);
}

static bool flecs_reconcile_scope_simple(
    const ecs_script_scope_t *scope)
{
    if (!scope) {
        return true;
    }

    ecs_script_node_t **stmts = ecs_vec_first(&scope->stmts);
    int32_t i, count = ecs_vec_count(&scope->stmts);
    for (i = 0; i < count; i ++) {
        switch(stmts[i]->kind) {
        case EcsAstTag:
        case EcsAstComponent:
        case EcsAstEntity:
        case EcsAstAnnotation:
            break;
        default:
            return false;
        }
    }

    return true;
}

static bool flecs_reconcile_matchable(
    const ecs_script_entity_t *node,
    bool compiled)
{
    if (!node->name || node->name_expr || !ecs_os_strcmp(node->name, "_")) {
        return false;
    }

    if (compiled && (node->symbol == -1 || node->is_type || node->is_event)) {
        return false;
    }

    return flecs_reconcile_scope_simple(node->scope);
}

static void flecs_reconcile_collect(
    ecs_vec_t *blocks,
    const ecs_script_scope_t *scope,
    int32_t parent,
    const char *prefix,
    bool compiled)
{
    if (!scope) {
        return;
    }

    ecs_script_node_t **stmts = ecs_vec_first(&scope->stmts);
    int32_t i, count = ecs_vec_count(&scope->stmts);
    for (i = 0; i < count; i ++) {
        if (stmts[i]->kind != EcsAstEntity) {
            continue;
        }

        const ecs_script_entity_t *node = (const ecs_script_entity_t*)stmts[i];
        if (!flecs_reconcile_matchable(node, compiled)) {
            continue;
        }

        char *key = prefix
            ? flecs_asprintf("%s.%s", prefix, node->name)
            : ecs_os_strdup(node->name);

        int32_t index = ecs_vec_count(blocks);
        flecs_reconcile_block_t *b = ecs_vec_append_t(
            NULL, blocks, flecs_reconcile_block_t);
        b->node = node;
        b->scope = scope;
        b->index = i;
        b->parent = parent;
        b->key = key;
        b->match = -1;
        b->dup = false;
        b->entity = 0;

        flecs_reconcile_collect(blocks, node->scope, index, key, compiled);
    }
}

typedef struct flecs_reconcile_key_t {
    const char *key;
    int32_t index;
} flecs_reconcile_key_t;

static int flecs_reconcile_key_compare(
    const void *a,
    const void *b)
{
    return ecs_os_strcmp(((const flecs_reconcile_key_t*)a)->key,
        ((const flecs_reconcile_key_t*)b)->key);
}

static flecs_reconcile_key_t* flecs_reconcile_sort(
    ecs_vec_t *blocks)
{
    flecs_reconcile_block_t *elems = ecs_vec_first(blocks);
    int32_t i, count = ecs_vec_count(blocks);
    flecs_reconcile_key_t *sorted = ecs_os_malloc_n(
        flecs_reconcile_key_t, count ? count : 1);
    for (i = 0; i < count; i ++) {
        sorted[i].key = elems[i].key;
        sorted[i].index = i;
    }

    qsort(sorted, flecs_itosize(count), sizeof(flecs_reconcile_key_t),
        flecs_reconcile_key_compare);

    for (i = 1; i < count; i ++) {
        if (!ecs_os_strcmp(sorted[i].key, sorted[i - 1].key)) {
            elems[sorted[i].index].dup = true;
            elems[sorted[i - 1].index].dup = true;
        }
    }

    return sorted;
}

static int32_t flecs_reconcile_find(
    const flecs_reconcile_key_t *sorted,
    int32_t count,
    const char *key)
{
    int32_t lo = 0, hi = count - 1;
    while (lo <= hi) {
        int32_t mid = lo + (hi - lo) / 2;
        int cmp = ecs_os_strcmp(sorted[mid].key, key);
        if (!cmp) {
            return sorted[mid].index;
        } else if (cmp < 0) {
            lo = mid + 1;
        } else {
            hi = mid - 1;
        }
    }

    return -1;
}

static void flecs_reconcile_header(
    const flecs_reconcile_block_t *b,
    const char **start,
    const char **end)
{
    ecs_script_node_t **stmts = ecs_vec_first(&b->scope->stmts);
    int32_t i = b->index;
    while (i > 0 && stmts[i - 1]->kind == EcsAstAnnotation) {
        i --;
    }

    *start = stmts[i]->pos;
    *end = b->node->scope && b->node->scope->open
        ? b->node->scope->open
        : b->node->node.end;
}

static ecs_entity_t flecs_reconcile_old_entity(
    ecs_world_t *world,
    ecs_entity_t script,
    const ecs_script_impl_t *prev,
    const ecs_script_entity_t *node)
{
    int32_t symbol = node->symbol;
    if (symbol < 0 || symbol >= ecs_vec_count(&prev->state.symbol_slots)) {
        return 0;
    }

    ecs_entity_t e = ecs_vec_get_t(&prev->state.symbol_slots,
        ecs_script_symbol_slot_t, symbol)->entity;
    if (!e || !ecs_is_alive(world, e) ||
        !ecs_has_pair(world, e, ecs_id(EcsScript), script))
    {
        return 0;
    }

    return e;
}

static bool flecs_reconcile_skeleton_eq(
    const ecs_script_scope_t *a,
    const ecs_script_scope_t *b)
{
    ecs_script_node_t **a_stmts = ecs_vec_first(&a->stmts);
    ecs_script_node_t **b_stmts = ecs_vec_first(&b->stmts);
    int32_t a_count = ecs_vec_count(&a->stmts);
    int32_t b_count = ecs_vec_count(&b->stmts);
    int32_t i = 0, j = 0;

    for (;;) {
        while (i < a_count && (a_stmts[i]->kind == EcsAstEntity ||
            a_stmts[i]->kind == EcsAstAnnotation))
        {
            i ++;
        }

        while (j < b_count && (b_stmts[j]->kind == EcsAstEntity ||
            b_stmts[j]->kind == EcsAstAnnotation))
        {
            j ++;
        }

        if (i == a_count || j == b_count) {
            return i == a_count && j == b_count;
        }

        if (!flecs_reconcile_node_eq(a_stmts[i], b_stmts[j])) {
            return false;
        }

        i ++;
        j ++;
    }
}

static bool flecs_reconcile_value_type_static(
    const ecs_world_t *world,
    ecs_entity_t type)
{
    if (!type || !ecs_is_alive(world, type)) {
        return false;
    }

    const EcsPrimitive *p = ecs_get(world, type, EcsPrimitive);
    if (p) {
        return p->kind != EcsEntity && p->kind != EcsId;
    }

    return ecs_has(world, type, EcsEnum) || ecs_has(world, type, EcsBitmask);
}

static bool flecs_reconcile_expr_static(
    const ecs_world_t *world,
    const ecs_expr_node_t *expr)
{
    if (!expr) {
        return true;
    }

    switch(expr->kind) {
    case EcsExprValue:
        return flecs_reconcile_value_type_static(world, expr->type);
    case EcsExprEmptyInitializer:
        return true;
    case EcsExprUnary:
        return flecs_reconcile_expr_static(
            world, ((const ecs_expr_unary_t*)expr)->expr);
    case EcsExprInitializer: {
        const ecs_expr_initializer_t *init =
            (const ecs_expr_initializer_t*)expr;
        const ecs_expr_initializer_element_t *elems =
            ecs_vec_first(&init->elements);
        int32_t i, count = ecs_vec_count(&init->elements);
        for (i = 0; i < count; i ++) {
            if (!flecs_reconcile_expr_static(world, elems[i].key) ||
                !flecs_reconcile_expr_static(world, elems[i].value))
            {
                return false;
            }
        }
        return true;
    }
    default:
        return false;
    }
}

static bool flecs_reconcile_id_static(
    const ecs_script_id_t *id)
{
    return !id->interface && !id->dynamic && !id->first_expr &&
        !id->second_expr && !id->index_expr && id->first_sp == -1 &&
        id->second_sp == -1;
}

static bool flecs_reconcile_stmt_static(
    const ecs_world_t *world,
    const ecs_script_node_t *node,
    const ecs_script_node_t *parsed)
{
    if (node->input || node->direct_input || node->internal.bits ||
        node->internal.ext || node->direct_internal.bits ||
        node->direct_internal.ext)
    {
        return false;
    }

    if (node->kind == EcsAstTag) {
        return flecs_reconcile_id_static(&((const ecs_script_tag_t*)node)->id);
    }

    if (node->kind == EcsAstComponent) {
        const ecs_script_component_t *c = (const ecs_script_component_t*)node;
        const ecs_script_component_t *p =
            (const ecs_script_component_t*)parsed;
        return flecs_reconcile_id_static(&c->id) &&
            flecs_reconcile_expr_static(world, p->expr);
    }

    return false;
}

static ecs_id_t flecs_reconcile_stmt_id(
    const ecs_script_node_t *node)
{
    if (node->kind == EcsAstTag) {
        return ((const ecs_script_tag_t*)node)->id.eval;
    }

    if (node->kind == EcsAstComponent) {
        return ((const ecs_script_component_t*)node)->id.eval;
    }

    return 0;
}

static bool flecs_reconcile_is_stmt(
    const ecs_script_node_t *node)
{
    return node->kind == EcsAstTag || node->kind == EcsAstComponent;
}

static bool flecs_reconcile_is_header_stmt(
    const ecs_script_scope_t *scope,
    const ecs_script_node_t *node)
{
    return !node->end || (scope->open && node->pos < scope->open);
}

static void flecs_reconcile_keep_add(
    ecs_script_reconcile_t *plan,
    const ecs_script_node_t *node,
    ecs_entity_t entity,
    ecs_id_t id)
{
    int32_t index = ecs_vec_count(&plan->keeps);
    flecs_reconcile_keep_t *k = ecs_vec_append_t(
        NULL, &plan->keeps, flecs_reconcile_keep_t);
    k->entity = entity;
    k->id = id;
    ecs_map_insert(&plan->keep, (uintptr_t)node, (uint64_t)index);
}

static bool flecs_reconcile_keep_stmts(
    ecs_script_reconcile_t *plan,
    const flecs_reconcile_block_t *old_block,
    const flecs_reconcile_block_t *new_block)
{
    ecs_world_t *world = plan->world;
    const ecs_script_scope_t *old_scope = old_block->node->scope;
    const ecs_script_scope_t *new_scope = new_block->node->scope;
    ecs_script_node_t **old_stmts = old_scope
        ? ecs_vec_first(&old_scope->stmts) : NULL;
    ecs_script_node_t **new_stmts = new_scope
        ? ecs_vec_first(&new_scope->stmts) : NULL;
    int32_t old_count = old_scope ? ecs_vec_count(&old_scope->stmts) : 0;
    int32_t new_count = new_scope ? ecs_vec_count(&new_scope->stmts) : 0;
    bool changed = false;

    bool *used = ecs_os_calloc_n(bool, old_count ? old_count : 1);
    int32_t i, j, old_header = 0;
    for (i = 0; i < new_count; i ++) {
        const ecs_script_node_t *n = new_stmts[i];
        if (!flecs_reconcile_is_stmt(n)) {
            continue;
        }

        bool header = flecs_reconcile_is_header_stmt(new_scope, n);
        bool kept = false;
        for (j = header ? old_header : 0; j < old_count; j ++) {
            const ecs_script_node_t *o = old_stmts[j];
            if (used[j] || !flecs_reconcile_is_stmt(o)) {
                continue;
            }

            if (header) {
                if (!flecs_reconcile_is_header_stmt(old_scope, o) ||
                    o->kind != n->kind)
                {
                    break;
                }

                old_header = j + 1;
            } else if (flecs_reconcile_is_header_stmt(old_scope, o) ||
                !flecs_reconcile_node_eq(o, n))
            {
                continue;
            }

            used[j] = true;

            ecs_id_t id = flecs_reconcile_stmt_id(o);
            if (id && ecs_id_is_valid(world, id) &&
                flecs_reconcile_stmt_static(world, o, n) &&
                ecs_owns_id(world, old_block->entity, id))
            {
                flecs_reconcile_keep_add(plan, n, old_block->entity, id);
                kept = true;
            }

            kept |= header;
            break;
        }

        changed |= !kept;
    }

    for (j = 0; j < old_count; j ++) {
        if (flecs_reconcile_is_stmt(old_stmts[j]) && !used[j]) {
            changed = true;
        }
    }

    ecs_os_free(used);
    return changed;
}

static bool flecs_reconcile_str_eq(
    const char *a,
    const char *b)
{
    if (!a || !b) {
        return a == b;
    }

    return !ecs_os_strcmp(a, b);
}

static bool flecs_reconcile_stmt_same_id(
    const ecs_script_node_t *a,
    const ecs_script_node_t *b)
{
    if (a->kind != b->kind) {
        return false;
    }

    if (a->kind != EcsAstComponent) {
        return flecs_reconcile_node_eq(a, b);
    }

    const ecs_script_component_t *ca = (const ecs_script_component_t*)a;
    const ecs_script_component_t *cb = (const ecs_script_component_t*)b;
    return flecs_reconcile_id_static(&ca->id) &&
        flecs_reconcile_id_static(&cb->id) &&
        flecs_reconcile_str_eq(ca->id.first, cb->id.first) &&
        flecs_reconcile_str_eq(ca->id.second, cb->id.second) &&
        ca->id.flag == cb->id.flag &&
        ca->is_collection == cb->is_collection &&
        ca->is_partial == cb->is_partial;
}

/* A block is reshaped when it adds or removes components, tags or children,
 * as opposed to a block of which only the values of components change. */
static bool flecs_reconcile_stmts_reshaped(
    const flecs_reconcile_block_t *old_block,
    const flecs_reconcile_block_t *new_block)
{
    const ecs_script_scope_t *old_scope = old_block->node->scope;
    const ecs_script_scope_t *new_scope = new_block->node->scope;
    ecs_script_node_t **old_stmts = old_scope
        ? ecs_vec_first(&old_scope->stmts) : NULL;
    ecs_script_node_t **new_stmts = new_scope
        ? ecs_vec_first(&new_scope->stmts) : NULL;
    int32_t old_count = old_scope ? ecs_vec_count(&old_scope->stmts) : 0;
    int32_t new_count = new_scope ? ecs_vec_count(&new_scope->stmts) : 0;
    int32_t i = 0, j = 0;

    for (;;) {
        while (i < old_count && old_stmts[i]->kind == EcsAstEntity) {
            i ++;
        }

        while (j < new_count && new_stmts[j]->kind == EcsAstEntity) {
            j ++;
        }

        if (i == old_count || j == new_count) {
            return i != old_count || j != new_count;
        }

        if (!flecs_reconcile_stmt_same_id(old_stmts[i], new_stmts[j])) {
            return true;
        }

        i ++;
        j ++;
    }
}

static bool flecs_reconcile_children_reshaped(
    const ecs_script_scope_t *scope,
    const ecs_map_t *nodes,
    const ecs_vec_t *blocks)
{
    if (!scope) {
        return false;
    }

    const flecs_reconcile_block_t *elems = ecs_vec_first(blocks);
    ecs_script_node_t **stmts = ecs_vec_first(&scope->stmts);
    int32_t i, count = ecs_vec_count(&scope->stmts);
    for (i = 0; i < count; i ++) {
        if (stmts[i]->kind != EcsAstEntity) {
            continue;
        }

        uint64_t *index = ecs_map_get(nodes, (uintptr_t)stmts[i]);
        if (!index) {
            return true;
        }

        const flecs_reconcile_block_t *b = &elems[*index];
        if (b->match == -1 || b->reshaped) {
            return true;
        }
    }

    return false;
}

static bool flecs_reconcile_children_changed(
    const ecs_script_scope_t *scope,
    const ecs_map_t *nodes,
    const ecs_vec_t *blocks)
{
    if (!scope) {
        return false;
    }

    const flecs_reconcile_block_t *elems = ecs_vec_first(blocks);
    ecs_script_node_t **stmts = ecs_vec_first(&scope->stmts);
    int32_t i, count = ecs_vec_count(&scope->stmts);
    for (i = 0; i < count; i ++) {
        if (stmts[i]->kind != EcsAstEntity) {
            continue;
        }

        uint64_t *index = ecs_map_get(nodes, (uintptr_t)stmts[i]);
        if (!index) {
            return true;
        }

        const flecs_reconcile_block_t *b = &elems[*index];
        if (b->match == -1 || b->changed) {
            return true;
        }
    }

    return false;
}

static void flecs_reconcile_values_add(
    ecs_map_t *map,
    ecs_entity_t e,
    ecs_id_t id)
{
    ecs_vec_t *v = ecs_map_get_deref(map, ecs_vec_t, e);
    if (!v) {
        v = ecs_os_calloc_t(ecs_vec_t);
        ecs_vec_init_t(NULL, v, ecs_id_t, 0);
        ecs_map_insert_ptr(map, e, v);
    }

    ecs_vec_append_t(NULL, v, ecs_id_t)[0] = id;
}

static void flecs_reconcile_values_fini(
    ecs_map_t *map)
{
    ecs_map_iter_t it = ecs_map_iter(map);
    while (ecs_map_next(&it)) {
        ecs_vec_t *v = ecs_map_ptr(&it);
        ecs_vec_fini_t(NULL, v, ecs_id_t);
        ecs_os_free(v);
    }

    ecs_map_fini(map);
}

/* The components of a block of which only the values changed, which the
 * instances of the entity get again. */
static void flecs_reconcile_changed_values(
    ecs_script_reconcile_t *plan,
    const flecs_reconcile_block_t *old_block,
    const flecs_reconcile_block_t *new_block)
{
    const ecs_script_scope_t *old_scope = old_block->node->scope;
    const ecs_script_scope_t *new_scope = new_block->node->scope;
    if (!old_scope || !new_scope) {
        return;
    }

    ecs_script_node_t **old_stmts = ecs_vec_first(&old_scope->stmts);
    ecs_script_node_t **new_stmts = ecs_vec_first(&new_scope->stmts);
    int32_t old_count = ecs_vec_count(&old_scope->stmts);
    int32_t new_count = ecs_vec_count(&new_scope->stmts);
    int32_t i = 0, j = 0;

    for (;;) {
        while (i < old_count && old_stmts[i]->kind == EcsAstEntity) {
            i ++;
        }

        while (j < new_count && new_stmts[j]->kind == EcsAstEntity) {
            j ++;
        }

        if (i == old_count || j == new_count) {
            break;
        }

        if (old_stmts[i]->kind == EcsAstComponent &&
            !flecs_reconcile_node_eq(old_stmts[i], new_stmts[j]))
        {
            ecs_id_t id = flecs_reconcile_stmt_id(old_stmts[i]);
            if (id && ecs_id_is_valid(plan->world, id)) {
                flecs_reconcile_values_add(
                    &plan->values, old_block->entity, id);
            }
        }

        i ++;
        j ++;
    }
}

static void flecs_reconcile_blocks_fini(
    ecs_vec_t *blocks)
{
    flecs_reconcile_block_t *elems = ecs_vec_first(blocks);
    int32_t i, count = ecs_vec_count(blocks);
    for (i = 0; i < count; i ++) {
        ecs_os_free(elems[i].key);
    }

    ecs_vec_fini_t(NULL, blocks, flecs_reconcile_block_t);
}

static void flecs_reconcile_detached_fini(
    ecs_vec_t *detached)
{
    flecs_reconcile_detached_t *elems = ecs_vec_first(detached);
    int32_t i, count = ecs_vec_count(detached);
    for (i = 0; i < count; i ++) {
        ecs_os_free(elems[i].name);
    }

    ecs_vec_clear(detached);
}

static void flecs_reconcile_free(
    ecs_script_reconcile_t *plan)
{
    flecs_reconcile_blocks_fini(&plan->old_blocks);
    flecs_reconcile_blocks_fini(&plan->new_blocks);
    ecs_map_fini(&plan->kept);
    ecs_map_fini(&plan->changed);
    ecs_map_fini(&plan->reshaped);
    ecs_map_fini(&plan->resync);
    flecs_reconcile_values_fini(&plan->values);
    ecs_map_fini(&plan->old_nodes);
    ecs_map_fini(&plan->new_nodes);
    ecs_map_fini(&plan->keep);
    ecs_vec_fini_t(NULL, &plan->keeps, flecs_reconcile_keep_t);
    ecs_vec_fini_t(NULL, &plan->entered, ecs_entity_t);
    ecs_map_fini(&plan->entered_set);
    ecs_vec_fini_t(NULL, &plan->deleting, ecs_entity_t);
    ecs_map_fini(&plan->deleting_set);
    flecs_reconcile_detached_fini(&plan->detached);
    ecs_vec_fini_t(NULL, &plan->detached, flecs_reconcile_detached_t);
    ecs_vec_fini_t(NULL, &plan->added, flecs_reconcile_keep_t);
    ecs_script_free(&plan->prev->pub);
    ecs_os_free(plan);
}

static void flecs_reconcile_match(
    ecs_script_reconcile_t *plan)
{
    ecs_world_t *world = plan->world;
    flecs_reconcile_key_t *old_sorted = flecs_reconcile_sort(
        &plan->old_blocks);
    flecs_reconcile_key_t *new_sorted = flecs_reconcile_sort(
        &plan->new_blocks);
    flecs_reconcile_block_t *olds = ecs_vec_first(&plan->old_blocks);
    flecs_reconcile_block_t *news = ecs_vec_first(&plan->new_blocks);
    int32_t i, count = ecs_vec_count(&plan->new_blocks);

    for (i = 0; i < count; i ++) {
        flecs_reconcile_block_t *n = &news[i];
        if (n->dup) {
            continue;
        }

        int32_t o_index = flecs_reconcile_find(
            old_sorted, ecs_vec_count(&plan->old_blocks), n->key);
        if (o_index == -1) {
            continue;
        }

        flecs_reconcile_block_t *o = &olds[o_index];
        if (o->dup) {
            continue;
        }

        if (n->parent != -1) {
            if (news[n->parent].match == -1 ||
                news[n->parent].match != o->parent)
            {
                continue;
            }
        } else if (o->parent != -1) {
            continue;
        }

        const char *o_start, *o_end, *n_start, *n_end;
        flecs_reconcile_header(o, &o_start, &o_end);
        flecs_reconcile_header(n, &n_start, &n_end);
        if (!flecs_reconcile_text_eq(o_start, o_end, n_start, n_end)) {
            continue;
        }

        ecs_entity_t e = flecs_reconcile_old_entity(
            world, plan->script, plan->prev, o->node);
        if (!e || ecs_map_get(&plan->kept, e)) {
            continue;
        }

        o->entity = e;
        o->match = i;
        n->match = o_index;
        n->entity = e;
        ecs_map_insert(&plan->kept, e, 1);
    }

    ecs_os_free(old_sorted);
    ecs_os_free(new_sorted);
}

static bool flecs_reconcile_generated_kept(
    const ecs_script_reconcile_t *plan,
    ecs_entity_t e)
{
    ecs_world_t *world = plan->world;
    int32_t depth = 0;
    while (e && depth ++ < 64) {
        if (!ecs_has_pair(world, e, EcsScriptTemplate, EcsWildcard)) {
            return false;
        }

        e = ecs_get_parent(world, e);
        if (e && ecs_map_get(&plan->kept, e)) {
            return true;
        }
    }

    return false;
}

/* Find the entities of the script that the new code does not keep, and take
 * the names of the topmost of them, so that compiling and evaluating the new
 * code does not find them. They are only deleted when the new code compiles. */
static void flecs_reconcile_detach(
    ecs_script_reconcile_t *plan)
{
    ecs_world_t *world = plan->world;

    ecs_iter_t it = ecs_each_pair_t(world, EcsScript, plan->script);
    while (ecs_each_next(&it)) {
        int32_t i;
        for (i = 0; i < it.count; i ++) {
            ecs_entity_t e = it.entities[i];
            if (!ecs_map_get(&plan->kept, e) &&
                !flecs_reconcile_generated_kept(plan, e))
            {
                ecs_vec_append_t(NULL, &plan->deleting, ecs_entity_t)[0] = e;
                ecs_map_insert(&plan->deleting_set, e, 1);
            }
        }
    }

    ecs_entity_t *elems = ecs_vec_first(&plan->deleting);
    int32_t i, count = ecs_vec_count(&plan->deleting);
    for (i = 0; i < count; i ++) {
        ecs_entity_t e = elems[i];
        ecs_entity_t parent = ecs_get_parent(world, e);
        if (parent && ecs_map_get(&plan->deleting_set, parent)) {
            continue;
        }

        const char *name = ecs_get_name(world, e);
        if (!name) {
            continue;
        }

        flecs_reconcile_detached_t *d = ecs_vec_append_t(
            NULL, &plan->detached, flecs_reconcile_detached_t);
        d->entity = e;
        d->name = ecs_os_strdup(name);
        ecs_set_name(world, e, NULL);
    }
}

static void flecs_reconcile_delete_rest(
    ecs_script_reconcile_t *plan)
{
    ecs_world_t *world = plan->world;
    flecs_reconcile_detached_fini(&plan->detached);

    ecs_entity_t *elems = ecs_vec_first(&plan->deleting);
    int32_t i, count = ecs_vec_count(&plan->deleting), deleted = 0;
    for (i = 0; i < count; i ++) {
        if (ecs_is_alive(world, elems[i])) {
            ecs_add_id(world, elems[i], EcsScriptReconcileDelete);
            deleted ++;
        }
    }

    if (deleted) {
        flecs_delete_with(world, EcsScriptReconcileDelete, true);
    }
}

/* Delete the entities that compiling new code created, and give the entities
 * that the new code would not have kept their names back. */
static void flecs_reconcile_restore(
    ecs_script_reconcile_t *plan)
{
    ecs_world_t *world = plan->world;
    ecs_vec_t created;
    ecs_vec_init_t(NULL, &created, ecs_entity_t, 0);

    ecs_iter_t it = ecs_each_pair_t(world, EcsScript, plan->script);
    while (ecs_each_next(&it)) {
        int32_t i;
        for (i = 0; i < it.count; i ++) {
            ecs_entity_t e = it.entities[i];
            if (!ecs_map_get(&plan->kept, e) &&
                !ecs_map_get(&plan->deleting_set, e) &&
                !flecs_reconcile_generated_kept(plan, e))
            {
                ecs_vec_append_t(NULL, &created, ecs_entity_t)[0] = e;
            }
        }
    }

    ecs_entity_t *elems = ecs_vec_first(&created);
    int32_t i, count = ecs_vec_count(&created);
    for (i = 0; i < count; i ++) {
        ecs_add_id(world, elems[i], EcsScriptReconcileDelete);
    }

    if (count) {
        flecs_delete_with(world, EcsScriptReconcileDelete, true);
    }

    ecs_vec_fini_t(NULL, &created, ecs_entity_t);

    flecs_reconcile_detached_t *detached = ecs_vec_first(&plan->detached);
    count = ecs_vec_count(&plan->detached);
    for (i = 0; i < count; i ++) {
        if (ecs_is_alive(world, detached[i].entity)) {
            ecs_set_name(world, detached[i].entity, detached[i].name);
        }
    }

    flecs_reconcile_detached_fini(&plan->detached);
}

/* Remember the components and tags that the new code adds to the entities it
 * keeps, so that they can be removed again when the new code fails. */
static void flecs_reconcile_record_added(
    ecs_script_reconcile_t *plan)
{
    ecs_world_t *world = plan->world;
    const flecs_reconcile_block_t *news = ecs_vec_first(&plan->new_blocks);
    int32_t i, count = ecs_vec_count(&plan->new_blocks);
    for (i = 0; i < count; i ++) {
        const flecs_reconcile_block_t *n = &news[i];
        const ecs_script_scope_t *scope = n->node->scope;
        if (n->match == -1 || !scope || !ecs_is_alive(world, n->entity)) {
            continue;
        }

        ecs_script_node_t **stmts = ecs_vec_first(&scope->stmts);
        int32_t j, stmt_count = ecs_vec_count(&scope->stmts);
        for (j = 0; j < stmt_count; j ++) {
            ecs_id_t id = flecs_reconcile_stmt_id(stmts[j]);
            if (!id || !ecs_id_is_valid(world, id) ||
                ecs_owns_id(world, n->entity, id))
            {
                continue;
            }

            flecs_reconcile_keep_t *a = ecs_vec_append_t(
                NULL, &plan->added, flecs_reconcile_keep_t);
            a->entity = n->entity;
            a->id = id;
        }
    }
}

static void flecs_reconcile_remove_added(
    ecs_script_reconcile_t *plan)
{
    ecs_world_t *world = plan->world;
    const flecs_reconcile_keep_t *added = ecs_vec_first(&plan->added);
    int32_t i, count = ecs_vec_count(&plan->added);
    for (i = 0; i < count; i ++) {
        if (ecs_is_alive(world, added[i].entity) &&
            ecs_id_is_valid(world, added[i].id) &&
            ecs_owns_id(world, added[i].entity, added[i].id))
        {
            ecs_remove_id(world, added[i].entity, added[i].id);
        }
    }
}

static void flecs_reconcile_invalidate_spawners(
    ecs_script_reconcile_t *plan)
{
    ecs_world_t *world = plan->world;
    ecs_map_iter_t it = ecs_map_iter(&plan->changed);
    while (ecs_map_next(&it)) {
        ecs_entity_t e = ecs_map_key(&it);
        if (!ecs_is_alive(world, e) || !ecs_has_id(world, e, EcsPrefab)) {
            continue;
        }

        for (; e; e = ecs_get_parent(world, e)) {
            if (ecs_has_id(world, e, ecs_id(EcsTreeSpawner))) {
                ecs_remove_id(world, e, ecs_id(EcsTreeSpawner));
            }
        }
    }
}

static bool flecs_reconcile_affected(
    const ecs_script_reconcile_t *plan,
    ecs_entity_t e);

static bool flecs_reconcile_chain_affected(
    const ecs_script_reconcile_t *plan,
    ecs_entity_t e,
    int32_t depth)
{
    if (flecs_reconcile_affected(plan, e)) {
        return true;
    }

    if (depth > 32) {
        return false;
    }

    ecs_entity_t base;
    int32_t i = 0;
    while ((base = ecs_get_target(plan->world, e, EcsIsA, i ++))) {
        if (flecs_reconcile_chain_affected(plan, base, depth + 1)) {
            return true;
        }
    }

    return false;
}

static bool flecs_reconcile_affected(
    const ecs_script_reconcile_t *plan,
    ecs_entity_t e)
{
    ecs_world_t *world = plan->world;
    if (!e || !ecs_is_alive(world, e)) {
        return true;
    }

    if (ecs_map_get(&plan->changed, e)) {
        return true;
    }

    ecs_script_runtime_t *rt = flecs_script_runtime_get(world);
    if (rt->reconcile_changed && ecs_map_get(rt->reconcile_changed, e)) {
        return true;
    }

    return ecs_has_pair(world, e, ecs_id(EcsScript), plan->script) &&
        !ecs_map_get(&plan->kept, e);
}

static bool flecs_reconcile_reshaped(
    const ecs_script_reconcile_t *plan,
    ecs_entity_t e)
{
    ecs_world_t *world = plan->world;
    if (!e || !ecs_is_alive(world, e)) {
        return true;
    }

    if (ecs_map_get(&plan->reshaped, e)) {
        return true;
    }

    ecs_script_runtime_t *rt = flecs_script_runtime_get(world);
    if (rt->reconcile_reshaped && ecs_map_get(rt->reconcile_reshaped, e)) {
        return true;
    }

    return ecs_has_pair(world, e, ecs_id(EcsScript), plan->script) &&
        !ecs_map_get(&plan->kept, e);
}

static bool flecs_reconcile_chain_reshaped(
    const ecs_script_reconcile_t *plan,
    ecs_entity_t e,
    int32_t depth)
{
    if (flecs_reconcile_reshaped(plan, e)) {
        return true;
    }

    if (depth > 32) {
        return false;
    }

    ecs_entity_t base;
    int32_t i = 0;
    while ((base = ecs_get_target(plan->world, e, EcsIsA, i ++))) {
        if (flecs_reconcile_chain_reshaped(plan, base, depth + 1)) {
            return true;
        }
    }

    return false;
}

/* Whether the instance must be created again because a base it inherits from
 * changed. When only the values of a base changed, the instance is kept and
 * the values are synchronized when the instance is evaluated, so that it
 * keeps its id and the ids of its children. */
static bool flecs_reconcile_base_affected(
    const ecs_script_reconcile_t *plan,
    const flecs_reconcile_block_t *o)
{
    ecs_world_t *world = plan->world;
    ecs_entity_t kind = o->node->eval_kind;
    if (kind && kind != EcsPrefab &&
        flecs_reconcile_chain_affected(plan, kind, 0))
    {
        return true;
    }

    ecs_entity_t base;
    int32_t i = 0;
    while ((base = ecs_get_target(world, o->entity, EcsIsA, i ++))) {
        if (flecs_reconcile_chain_reshaped(plan, base, 0)) {
            return true;
        }
    }

    const ecs_script_scope_t *scope = o->node->scope;
    if (scope) {
        ecs_script_node_t **stmts = ecs_vec_first(&scope->stmts);
        int32_t count = ecs_vec_count(&scope->stmts);
        for (i = 0; i < count; i ++) {
            ecs_id_t id = flecs_reconcile_stmt_id(stmts[i]);
            if (ECS_IS_PAIR(id) && ECS_PAIR_FIRST(id) == EcsIsA) {
                if (!ecs_id_is_valid(world, id) ||
                    flecs_reconcile_chain_reshaped(
                        plan, ecs_pair_second(world, id), 0))
                {
                    return true;
                }
            }
        }
    }

    return false;
}

static bool flecs_reconcile_bases_changed(
    const ecs_script_reconcile_t *plan,
    ecs_entity_t e)
{
    ecs_entity_t base;
    int32_t i = 0;
    while ((base = ecs_get_target(plan->world, e, EcsIsA, i ++))) {
        if (flecs_reconcile_chain_affected(plan, base, 0)) {
            return true;
        }
    }

    return false;
}

static void flecs_reconcile_drop(
    ecs_script_reconcile_t *plan,
    int32_t index)
{
    flecs_reconcile_block_t *olds = ecs_vec_first(&plan->old_blocks);
    flecs_reconcile_block_t *news = ecs_vec_first(&plan->new_blocks);
    flecs_reconcile_block_t *n = &news[index];
    flecs_reconcile_block_t *o = &olds[n->match];

    ecs_map_remove(&plan->kept, o->entity);
    ecs_map_ensure(&plan->changed, o->entity)[0] = 1;
    ecs_map_ensure(&plan->reshaped, o->entity)[0] = 1;
    o->match = -1;
    n->match = -1;
    n->entity = 0;

    int32_t p = n->parent;
    while (p != -1 && news[p].match != -1) {
        news[p].changed = true;
        news[p].reshaped = true;
        olds[news[p].match].changed = true;
        olds[news[p].match].reshaped = true;
        ecs_map_ensure(&plan->changed, news[p].entity)[0] = 1;
        ecs_map_ensure(&plan->reshaped, news[p].entity)[0] = 1;
        p = news[p].parent;
    }
}

static void flecs_reconcile_drop_instances(
    ecs_script_reconcile_t *plan)
{
    flecs_reconcile_block_t *olds = ecs_vec_first(&plan->old_blocks);
    flecs_reconcile_block_t *news = ecs_vec_first(&plan->new_blocks);
    int32_t i, count = ecs_vec_count(&plan->new_blocks);
    bool dropped;

    do {
        dropped = false;
        for (i = 0; i < count; i ++) {
            flecs_reconcile_block_t *n = &news[i];
            if (n->match == -1) {
                continue;
            }

            flecs_reconcile_block_t *o = &olds[n->match];
            if ((n->parent == -1 || news[n->parent].match != -1) &&
                !flecs_reconcile_base_affected(plan, o))
            {
                continue;
            }

            flecs_reconcile_drop(plan, i);
            dropped = true;
        }
    } while (dropped);

    for (i = 0; i < count; i ++) {
        flecs_reconcile_block_t *n = &news[i];
        if (n->match != -1 && flecs_reconcile_bases_changed(plan, n->entity)) {
            ecs_map_ensure(&plan->resync, n->entity)[0] = 1;
        }
    }
}

static bool flecs_reconcile_inherits(
    const ecs_world_t *world,
    ecs_entity_t e,
    ecs_entity_t base,
    int32_t depth)
{
    ecs_entity_t b;
    int32_t i = 0;
    while ((b = ecs_get_target(world, e, EcsIsA, i ++))) {
        if (b == base || (depth < 32 &&
            flecs_reconcile_inherits(world, b, base, depth + 1)))
        {
            return true;
        }
    }

    return false;
}

static bool flecs_reconcile_instance_child(
    const ecs_world_t *world,
    ecs_entity_t parent,
    ecs_entity_t child)
{
    ecs_entity_t b;
    int32_t i = 0;
    while ((b = ecs_get_target(world, child, EcsIsA, i ++))) {
        ecs_entity_t base_parent = ecs_get_parent(world, b);
        if (base_parent &&
            flecs_reconcile_inherits(world, parent, base_parent, 0))
        {
            return true;
        }
    }

    return false;
}

static bool flecs_reconcile_runtime_children(
    const ecs_world_t *world,
    ecs_entity_t e,
    int32_t depth)
{
    ecs_iter_t it = ecs_children(world, e);
    while (ecs_children_next(&it)) {
        int32_t i;
        for (i = 0; i < it.count; i ++) {
            ecs_entity_t c = it.entities[i];
            if (ecs_has_pair(world, c, ecs_id(EcsScript), EcsWildcard)) {
                continue;
            }

            if ((ecs_has_pair(world, c, EcsScriptTemplate, EcsWildcard) ||
                flecs_reconcile_instance_child(world, e, c)) &&
                (depth >= 32 ||
                !flecs_reconcile_runtime_children(world, c, depth + 1)))
            {
                continue;
            }

            ecs_iter_fini(&it);
            return true;
        }
    }

    return false;
}

static void flecs_reconcile_drop_runtime(
    ecs_script_reconcile_t *plan)
{
    flecs_reconcile_block_t *news = ecs_vec_first(&plan->new_blocks);
    int32_t i, count = ecs_vec_count(&plan->new_blocks);
    for (i = 0; i < count; i ++) {
        if (news[i].match != -1 && flecs_reconcile_runtime_children(
            plan->world, news[i].entity, 0))
        {
            flecs_reconcile_drop(plan, i);
        }
    }
}

static void flecs_reconcile_index_nodes(
    ecs_map_t *map,
    const ecs_vec_t *blocks)
{
    const flecs_reconcile_block_t *elems = ecs_vec_first(blocks);
    int32_t i, count = ecs_vec_count(blocks);
    for (i = 0; i < count; i ++) {
        ecs_map_insert(map, (uintptr_t)elems[i].node, (uint64_t)i);
    }
}

ecs_script_reconcile_t* flecs_script_reconcile_begin(
    ecs_world_t *world,
    ecs_entity_t script,
    ecs_script_impl_t *prev,
    ecs_script_impl_t *next,
    bool reset)
{
    ecs_script_reconcile_t *plan = ecs_os_calloc_t(ecs_script_reconcile_t);
    plan->world = world;
    plan->reset = reset;
    plan->script = script;
    plan->prev = prev;
    plan->next = next;
    ecs_vec_init_t(NULL, &plan->old_blocks, flecs_reconcile_block_t, 0);
    ecs_vec_init_t(NULL, &plan->new_blocks, flecs_reconcile_block_t, 0);
    ecs_map_init(&plan->kept, NULL);
    ecs_map_init(&plan->changed, NULL);
    ecs_map_init(&plan->reshaped, NULL);
    ecs_map_init(&plan->resync, NULL);
    ecs_map_init(&plan->values, NULL);
    ecs_map_init(&plan->old_nodes, NULL);
    ecs_map_init(&plan->new_nodes, NULL);
    ecs_map_init(&plan->keep, NULL);
    ecs_vec_init_t(NULL, &plan->keeps, flecs_reconcile_keep_t, 0);
    ecs_vec_init_t(NULL, &plan->entered, ecs_entity_t, 0);
    ecs_map_init(&plan->entered_set, NULL);
    ecs_vec_init_t(NULL, &plan->deleting, ecs_entity_t, 0);
    ecs_map_init(&plan->deleting_set, NULL);
    ecs_vec_init_t(NULL, &plan->detached, flecs_reconcile_detached_t, 0);
    ecs_vec_init_t(NULL, &plan->added, flecs_reconcile_keep_t, 0);

    flecs_reconcile_collect(&plan->old_blocks, prev->root, -1, NULL, true);
    flecs_reconcile_collect(&plan->new_blocks, next->root, -1, NULL, false);
    flecs_reconcile_index_nodes(&plan->old_nodes, &plan->old_blocks);
    flecs_reconcile_index_nodes(&plan->new_nodes, &plan->new_blocks);
    flecs_reconcile_match(plan);

    bool precise = flecs_reconcile_skeleton_eq(prev->root, next->root);
    flecs_reconcile_block_t *olds = ecs_vec_first(&plan->old_blocks);
    flecs_reconcile_block_t *news = ecs_vec_first(&plan->new_blocks);
    int32_t i, count = ecs_vec_count(&plan->new_blocks);
    for (i = count - 1; i >= 0; i --) {
        flecs_reconcile_block_t *n = &news[i];
        if (n->match == -1) {
            continue;
        }

        flecs_reconcile_block_t *o = &olds[n->match];
        bool changed = true, reshaped = true;
        if (precise) {
            changed = flecs_reconcile_keep_stmts(plan, o, n);
            changed |= flecs_reconcile_children_changed(
                n->node->scope, &plan->new_nodes, &plan->new_blocks);
            changed |= flecs_reconcile_children_changed(
                o->node->scope, &plan->old_nodes, &plan->old_blocks);
            reshaped = changed && (flecs_reconcile_stmts_reshaped(o, n) ||
                flecs_reconcile_children_reshaped(
                    n->node->scope, &plan->new_nodes, &plan->new_blocks) ||
                flecs_reconcile_children_reshaped(
                    o->node->scope, &plan->old_nodes, &plan->old_blocks));
        }

        n->changed = changed;
        o->changed = changed;
        n->reshaped = reshaped;
        o->reshaped = reshaped;
        if (changed) {
            ecs_map_ensure(&plan->changed, o->entity)[0] = 1;
        }
        if (reshaped) {
            ecs_map_ensure(&plan->reshaped, o->entity)[0] = 1;
        } else if (changed) {
            flecs_reconcile_changed_values(plan, o, n);
        }
    }

    if (reset) {
        flecs_reconcile_drop_runtime(plan);
    }

    flecs_reconcile_drop_instances(plan);
    flecs_reconcile_detach(plan);

    ecs_script_runtime_t *rt = flecs_script_runtime_get(world);
    plan->outer = rt->reconcile;
    rt->reconcile = plan;

    return plan;
}

void flecs_script_reconcile_commit(
    ecs_script_reconcile_t *plan)
{
    ecs_world_t *world = plan->world;
    ecs_script_runtime_t *rt = flecs_script_runtime_get(world);
    if (rt->reconcile_changed) {
        ecs_map_iter_t mit = ecs_map_iter(&plan->changed);
        while (ecs_map_next(&mit)) {
            ecs_map_ensure(rt->reconcile_changed, ecs_map_key(&mit))[0] = 1;
        }

        mit = ecs_map_iter(&plan->reshaped);
        while (ecs_map_next(&mit)) {
            ecs_map_ensure(rt->reconcile_reshaped, ecs_map_key(&mit))[0] = 1;
        }

        mit = ecs_map_iter(&plan->values);
        while (ecs_map_next(&mit)) {
            const ecs_vec_t *v = ecs_map_ptr(&mit);
            const ecs_id_t *ids = ecs_vec_first(v);
            int32_t k, id_count = ecs_vec_count(v);
            for (k = 0; k < id_count; k ++) {
                flecs_reconcile_values_add(
                    rt->reconcile_values, ecs_map_key(&mit), ids[k]);
            }
        }
    }

    flecs_reconcile_invalidate_spawners(plan);
    flecs_reconcile_delete_rest(plan);

    flecs_reconcile_block_t *olds = ecs_vec_first(&plan->old_blocks);
    flecs_reconcile_block_t *news = ecs_vec_first(&plan->new_blocks);
    int32_t i, count = ecs_vec_count(&plan->new_blocks);
    for (i = 0; i < count; i ++) {
        flecs_reconcile_block_t *n = &news[i];
        if (n->match != -1 && !ecs_is_alive(world, n->entity)) {
            olds[n->match].match = -1;
            olds[n->match].entity = 0;
            n->match = -1;
            n->entity = 0;
        }
    }

    flecs_reconcile_record_added(plan);
    plan->committed = true;
}

void flecs_script_reconcile_cycle_push(
    ecs_world_t *world)
{
    ecs_script_runtime_t *rt = flecs_script_runtime_get(world);
    if (!rt->reconcile_depth ++) {
        rt->reconcile_changed = ecs_os_calloc_t(ecs_map_t);
        ecs_map_init(rt->reconcile_changed, NULL);
        rt->reconcile_reshaped = ecs_os_calloc_t(ecs_map_t);
        ecs_map_init(rt->reconcile_reshaped, NULL);
        rt->reconcile_values = ecs_os_calloc_t(ecs_map_t);
        ecs_map_init(rt->reconcile_values, NULL);
    }
}

void flecs_script_reconcile_cycle_pop(
    ecs_world_t *world)
{
    ecs_script_runtime_t *rt = flecs_script_runtime_get(world);
    if (!-- rt->reconcile_depth) {
        ecs_map_fini(rt->reconcile_changed);
        ecs_os_free(rt->reconcile_changed);
        rt->reconcile_changed = NULL;
        ecs_map_fini(rt->reconcile_reshaped);
        ecs_os_free(rt->reconcile_reshaped);
        rt->reconcile_reshaped = NULL;
        flecs_reconcile_values_fini(rt->reconcile_values);
        ecs_os_free(rt->reconcile_values);
        rt->reconcile_values = NULL;
    }
}

bool flecs_script_reconcile_retained(
    const ecs_script_eval_visitor_t *v,
    const void *node,
    ecs_entity_t src,
    ecs_id_t id)
{
    ecs_script_reconcile_t *plan = flecs_script_runtime_get(
        v->world)->reconcile;
    if (!plan || v->template_instance || v->base.script != plan->next) {
        return false;
    }

    uint64_t *index = ecs_map_get(&plan->keep, (uintptr_t)node);
    if (!index) {
        return false;
    }

    const flecs_reconcile_keep_t *k = ecs_vec_get_t(
        &plan->keeps, flecs_reconcile_keep_t, (int32_t)*index);
    return k->entity == src && k->id == id && ecs_owns_id(v->world, src, id);
}

bool flecs_script_reconcile_unchanged(
    const ecs_script_eval_visitor_t *v,
    const void *node,
    ecs_entity_t src,
    ecs_id_t id,
    const ecs_type_info_t *ti,
    const void *value)
{
    if (!flecs_script_reconcile_retained(v, node, src, id) ||
        !ecs_owns_id(v->world, src, id))
    {
        return false;
    }

    const void *cur = ecs_get_id(v->world, src, id);
    if (!cur) {
        return false;
    }

    if (ti->hooks.equals &&
        !(ti->hooks.flags & ECS_TYPE_HOOK_EQUALS_ILLEGAL))
    {
        return flecs_type_info_equals(cur, value, ti);
    }

    if (!ti->hooks.copy && !ti->hooks.dtor) {
        return !ecs_os_memcmp(cur, value, ti->size);
    }

    return false;
}

static bool flecs_reconcile_value_eq(
    const ecs_type_info_t *ti,
    const void *a,
    const void *b)
{
    if (ti->hooks.equals &&
        !(ti->hooks.flags & ECS_TYPE_HOOK_EQUALS_ILLEGAL))
    {
        return flecs_type_info_equals(a, b, ti);
    }

    if (!ti->hooks.copy && !ti->hooks.dtor) {
        return !ecs_os_memcmp(a, b, ti->size);
    }

    return false;
}

static void flecs_reconcile_resync_ids(
    ecs_script_reconcile_t *plan,
    ecs_entity_t inst,
    ecs_entity_t base,
    const ecs_vec_t *values)
{
    ecs_world_t *world = plan->world;
    const ecs_id_t *ids = ecs_vec_first(values);
    int32_t i, count = ecs_vec_count(values);
    for (i = 0; i < count; i ++) {
        ecs_id_t id = ids[i];
        const ecs_type_info_t *ti = ecs_get_type_info(world, id);
        if (!ti || !ti->size) {
            continue;
        }

        ecs_component_record_t *cr = flecs_components_get(world, id);
        if (!cr || (cr->flags & EcsIdOnInstantiateDontInherit)) {
            continue;
        }

        if (!ecs_owns_id(world, inst, id) || !ecs_owns_id(world, base, id)) {
            continue;
        }

        const void *src = ecs_get_id(world, base, id);
        const void *dst = ecs_get_id(world, inst, id);
        if (!src || !dst || flecs_reconcile_value_eq(ti, src, dst)) {
            continue;
        }

        ecs_set_id(world, inst, id, flecs_itosize(ti->size), src);
    }
}

/* Set the components of a base of which the script changed the values on the
 * instance, as the instance got them when it was instantiated. The children of
 * the instance are matched with the children of the base by name, as
 * instantiation names them. Values the script sets on the instance are set
 * again when the script evaluates the instance after this. */
static void flecs_reconcile_resync_values(
    ecs_script_reconcile_t *plan,
    ecs_entity_t inst,
    ecs_entity_t base,
    int32_t depth)
{
    ecs_world_t *world = plan->world;
    if (depth > 32 || !ecs_is_alive(world, base)) {
        return;
    }

    const ecs_vec_t *values = ecs_map_get_deref(&plan->values, ecs_vec_t, base);
    if (values) {
        flecs_reconcile_resync_ids(plan, inst, base, values);
    }

    ecs_script_runtime_t *rt = flecs_script_runtime_get(world);
    values = rt->reconcile_values
        ? ecs_map_get_deref(rt->reconcile_values, ecs_vec_t, base) : NULL;
    if (values) {
        flecs_reconcile_resync_ids(plan, inst, base, values);
    }

    ecs_vec_t children;
    ecs_vec_init_t(NULL, &children, ecs_entity_t, 0);
    ecs_iter_t it = ecs_children(world, base);
    while (ecs_children_next(&it)) {
        int32_t i;
        for (i = 0; i < it.count; i ++) {
            ecs_vec_append_t(NULL, &children, ecs_entity_t)[0] =
                it.entities[i];
        }
    }

    ecs_entity_t *elems = ecs_vec_first(&children);
    int32_t i, count = ecs_vec_count(&children);
    for (i = 0; i < count; i ++) {
        const char *name = ecs_get_name(world, elems[i]);
        if (!name) {
            continue;
        }

        ecs_entity_t child = ecs_lookup_child(world, inst, name);
        if (child) {
            flecs_reconcile_resync_values(plan, child, elems[i], depth + 1);
        }
    }

    ecs_vec_fini_t(NULL, &children, ecs_entity_t);
}

static void flecs_reconcile_resync(
    ecs_script_reconcile_t *plan,
    ecs_entity_t inst)
{
    ecs_entity_t base;
    int32_t i = 0;
    while ((base = ecs_get_target(plan->world, inst, EcsIsA, i ++))) {
        flecs_reconcile_resync_values(plan, inst, base, 0);
    }
}

void flecs_script_reconcile_entered(
    const ecs_script_eval_visitor_t *v,
    ecs_entity_t entity)
{
    ecs_script_reconcile_t *plan = flecs_script_runtime_get(
        v->world)->reconcile;
    if (!plan || v->template_instance || v->base.script != plan->next ||
        v->script_tag != ecs_pair_t(EcsScript, plan->script))
    {
        return;
    }

    if (ecs_map_get(&plan->entered_set, entity)) {
        return;
    }

    if (ecs_map_get(&plan->resync, entity)) {
        ecs_map_remove(&plan->resync, entity);
        flecs_reconcile_resync(plan, entity);
    }

    ecs_map_insert(&plan->entered_set, entity, 1);
    ecs_vec_append_t(NULL, &plan->entered, ecs_entity_t)[0] = entity;
}

static bool flecs_reconcile_has_id(
    const ecs_script_scope_t *scope,
    ecs_id_t id)
{
    ecs_script_node_t **stmts = ecs_vec_first(&scope->stmts);
    int32_t i, count = ecs_vec_count(&scope->stmts);
    for (i = 0; i < count; i ++) {
        if (flecs_reconcile_stmt_id(stmts[i]) == id) {
            return true;
        }
    }

    return false;
}

static void flecs_reconcile_remove_ids(
    ecs_script_reconcile_t *plan,
    const flecs_reconcile_block_t *old_block,
    const flecs_reconcile_block_t *new_block)
{
    ecs_world_t *world = plan->world;
    const ecs_script_scope_t *old_scope = old_block->node->scope;
    const ecs_script_scope_t *new_scope = new_block->node->scope;
    if (!old_scope) {
        return;
    }

    ecs_script_node_t **stmts = ecs_vec_first(&old_scope->stmts);
    int32_t i, count = ecs_vec_count(&old_scope->stmts);
    for (i = 0; i < count; i ++) {
        ecs_id_t id = flecs_reconcile_stmt_id(stmts[i]);
        if (!id || (new_scope && flecs_reconcile_has_id(new_scope, id))) {
            continue;
        }

        if (ecs_id_is_valid(world, id) &&
            ecs_owns_id(world, old_block->entity, id))
        {
            ecs_remove_id(world, old_block->entity, id);
        }
    }
}

static void flecs_reconcile_order(
    ecs_script_reconcile_t *plan)
{
    ecs_world_t *world = plan->world;
    ecs_entity_t *entered = ecs_vec_first(&plan->entered);
    int32_t count = ecs_vec_count(&plan->entered);
    if (!count || !ecs_map_count(&plan->kept)) {
        return;
    }

    ecs_map_t parents;
    ecs_map_init(&parents, NULL);
    ecs_vec_t desired;
    ecs_vec_init_t(NULL, &desired, ecs_entity_t, 0);

    int32_t i;
    for (i = 0; i < count; i ++) {
        if (!ecs_is_alive(world, entered[i])) {
            continue;
        }

        ecs_entity_t parent = ecs_get_parent(world, entered[i]);
        if (!parent || ecs_map_get(&parents, parent)) {
            continue;
        }

        ecs_map_insert(&parents, parent, 1);

        ecs_component_record_t *cr = flecs_components_get(
            world, ecs_childof(parent));
        if (!cr || (cr->flags & (EcsIdOrderedChildren|EcsIdPrefabChildren)) !=
            EcsIdOrderedChildren)
        {
            continue;
        }

        ecs_vec_clear(&desired);
        int32_t j;
        for (j = i; j < count; j ++) {
            if (ecs_is_alive(world, entered[j]) &&
                ecs_get_parent(world, entered[j]) == parent)
            {
                ecs_vec_append_t(NULL, &desired, ecs_entity_t)[0] = entered[j];
            }
        }

        ecs_entities_t children = ecs_get_ordered_children(world, parent);
        if (children.count < 2) {
            continue;
        }

        ecs_entity_t *order = ecs_os_malloc_n(ecs_entity_t, children.count);
        ecs_os_memcpy_n(order, children.ids, ecs_entity_t, children.count);

        ecs_entity_t *want = ecs_vec_first(&desired);
        int32_t want_count = ecs_vec_count(&desired), next = 0, k;
        bool changed = false;
        for (k = 0; k < children.count; k ++) {
            if (!ecs_map_get(&plan->entered_set, order[k])) {
                continue;
            }

            if (next >= want_count) {
                break;
            }

            if (order[k] != want[next]) {
                order[k] = want[next];
                changed = true;
            }

            next ++;
        }

        if (changed && next == want_count) {
            ecs_set_child_order(world, parent, order, children.count);
        }

        ecs_os_free(order);
    }

    ecs_vec_fini_t(NULL, &desired, ecs_entity_t);
    ecs_map_fini(&parents);
}

void flecs_script_reconcile_end(
    ecs_script_reconcile_t *plan,
    bool success)
{
    ecs_world_t *world = plan->world;
    ecs_script_runtime_t *rt = flecs_script_runtime_get(world);
    rt->reconcile = plan->outer;

    if (!ecs_is_alive(world, plan->script)) {
        flecs_reconcile_free(plan);
        return;
    }

    if (!plan->committed) {
        flecs_reconcile_restore(plan);
        flecs_reconcile_free(plan);
        return;
    }

    if (!success) {
        flecs_reconcile_remove_added(plan);
        flecs_reconcile_free(plan);
        return;
    }

    flecs_reconcile_block_t *olds = ecs_vec_first(&plan->old_blocks);
    flecs_reconcile_block_t *news = ecs_vec_first(&plan->new_blocks);
    int32_t i, count = ecs_vec_count(&plan->new_blocks);
    for (i = 0; i < count; i ++) {
        flecs_reconcile_block_t *n = &news[i];
        if (n->match == -1) {
            continue;
        }

        flecs_reconcile_block_t *o = &olds[n->match];
        ecs_entity_t e = o->entity;
        if (!ecs_is_alive(world, e)) {
            continue;
        }

        if (!ecs_map_get(&plan->entered_set, e)) {
            if (ecs_has_pair(world, e, ecs_id(EcsScript), plan->script)) {
                ecs_delete(world, e);
            }
            continue;
        }

        flecs_reconcile_remove_ids(plan, o, n);
    }

    if (rt->reconcile_changed) {
        ecs_entity_t *entered = ecs_vec_first(&plan->entered);
        int32_t count_entered = ecs_vec_count(&plan->entered);
        for (i = 0; i < count_entered; i ++) {
            if (!ecs_map_get(&plan->kept, entered[i])) {
                ecs_map_ensure(rt->reconcile_changed, entered[i])[0] = 1;
                ecs_map_ensure(rt->reconcile_reshaped, entered[i])[0] = 1;
            }
        }
    }

    flecs_reconcile_order(plan);
    flecs_reconcile_free(plan);
}

#endif
