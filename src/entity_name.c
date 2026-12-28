/**
 * @file entity_name.c
 * @brief Functions for working with named entities.
 */

#include "private_api.h"

#define ECS_NAME_BUFFER_LENGTH (64)

static const EcsIdentifier* flecs_record_get_name(
    const ecs_record_t *r)
{
    ecs_table_t *table = r->table;
    if (!(table->flags & EcsTableHasName)) {
        return NULL;
    }

    return ecs_table_get_column(
        table, table->name_column, ECS_RECORD_TO_ROW(r->row));
}

static ecs_entity_t flecs_record_get_parent(
    const ecs_world_t *world,
    const ecs_record_t *r)
{
    ecs_table_t *table = r->table;
    if (table->flags & EcsTableHasParent) {
        int32_t column = table->component_map[ecs_id(EcsParent)];
        ecs_assert(column > 0, ECS_INTERNAL_ERROR, NULL);
        const EcsParent *p = ecs_table_get_column(
            table, column - 1, ECS_RECORD_TO_ROW(r->row));
        return p->value;
    }

    if (table->flags & EcsTableHasChildOf) {
        ecs_component_record_t *cr = flecs_table_get_childof_cr(world, table);
        return flecs_entities_get_alive(world, ECS_PAIR_SECOND(cr->id));
    }

    return 0;
}

static bool flecs_path_append(
    const ecs_world_t *world, 
    ecs_entity_t parent, 
    ecs_entity_t child, 
    const char *sep,
    const char *prefix,
    ecs_strbuf_t *buf,
    bool escape)
{
    flecs_poly_assert(world, ecs_world_t);
    ecs_assert(sep[0] != 0, ECS_INVALID_PARAMETER, NULL);
#ifndef FLECS_PARSER
    if (escape) {
        ecs_abort(ECS_UNSUPPORTED,
            "escaped paths require the FLECS_PARSER addon");
    }
#endif

    ecs_entity_t cur = 0;
    const char *name = NULL;
    ecs_size_t name_len = 0;

    ecs_record_t *r = child ? flecs_entities_try(world, child) : NULL;
    if (r) {
        ecs_assert(r->table != NULL, ECS_INTERNAL_ERROR, NULL);
        const EcsIdentifier *id = flecs_record_get_name(r);

        if (id) {
            cur = flecs_record_get_parent(world, r);
            if (cur) {
                ecs_assert(cur != child, ECS_CYCLE_DETECTED, NULL);
                if (cur != parent && (cur != EcsFlecsCore || prefix != NULL)) {
                    flecs_path_append(world, parent, cur, sep, prefix, buf, escape);
                    if (!sep[1]) {
                        ecs_strbuf_appendch(buf, sep[0]);
                    } else {
                        ecs_strbuf_appendstr(buf, sep);
                    }
                }
            } else if (prefix && prefix[0]) {
                if (!prefix[1]) {
                    ecs_strbuf_appendch(buf, prefix[0]);
                } else {
                    ecs_strbuf_appendstr(buf, prefix);
                }
            }

            name = id->value;
            name_len = id->length;
        }
    }

    if (name) {
        /* Check if we need to escape separator character */
        const char *sep_in_name = NULL;
        ecs_size_t sep_len = ecs_os_strlen(sep);
        if (sep_len == 1) {
            sep_in_name = strchr(name, sep[0]);
        } else {
            sep_in_name = strstr(name, sep);
        }

        if (sep_in_name || escape) {
            const char *name_ptr;
            char ch;
            int32_t template_nesting = 0;
            for (name_ptr = name; (ch = name_ptr[0]); name_ptr ++) {
                if (sep_len > 1) {
                    if (ch == '<') {
                        template_nesting ++;
                    } else if (ch == '>' && template_nesting) {
                        template_nesting --;
                    }
                }

                if (ch != sep[0] || (sep_len > 1 && (template_nesting ||
                    ecs_os_strncmp(name_ptr, sep, sep_len))))
                {
                    if (escape) {
                        flecs_json_append_escaped_ch(buf, ch);
                    } else {
                        ecs_strbuf_appendch(buf, ch);
                    }
                } else {
                    if (!escape) {
                        ecs_strbuf_appendch(buf, '\\');
                        ecs_strbuf_appendch(buf, sep[0]);
                    } else {
                        ecs_strbuf_appendlit(buf, "\\\\");
                        flecs_json_append_escaped_ch(buf, ch);
                    }
                }
            }
        } else {
            ecs_strbuf_appendstrn(buf, name, name_len);
        }
    } else {
        ecs_strbuf_appendch(buf, '#');
        ecs_strbuf_appendint(buf, flecs_uto(int64_t, (uint32_t)child));
    }

    return cur != 0;
}

bool flecs_name_to_id(
    const char *name,
    ecs_size_t len,
    uint64_t *id_out)
{
    if (name[0] != '#' || len < 2) {
        return false;
    }

    uint64_t value = 0;
    ecs_size_t i;
    for (i = 1; i < len; i ++) {
        uint64_t digit = (uint64_t)(name[i] - '0');
        if (name[i] < '0' || digit > 9 || value > (UINT64_MAX - digit) / 10) {
            return false;
        }

        value = value * 10 + digit;
    }

    *id_out = value;
    return true;
}

static ecs_entity_t flecs_get_builtin(
    const char *name)
{
    if (name[0] == '.' && name[1] == '\0') {
        return EcsThis;
    } else if (name[0] == '*' && name[1] == '\0') {
        return EcsWildcard;
    } else if (name[0] == '_' && name[1] == '\0') {
        return EcsAny;
    } else if (name[0] == '$' && name[1] == '\0') {
        return EcsVariable;
    }

    return 0;
}

static const char* flecs_path_elem(
    const char *path,
    const char *sep,
    char **buffer_out,
    ecs_size_t *size_out)
{
    char *buffer = NULL;
    if (buffer_out) {
        buffer = *buffer_out;
    }

    const char *ptr;
    char ch;
    char sep0 = sep[0];
    ecs_size_t sep_len = ecs_os_strlen(sep);
    int32_t template_nesting = 0;
    int32_t pos = 0;
    ecs_size_t size = size_out ? *size_out : 0;

    for (ptr = path; (ch = *ptr); ptr ++) {
        bool escaped = false;
        if (ch == '<') {
            template_nesting ++;
        } else if (ch == '>') {
            if (template_nesting > 0) {
                template_nesting --;
            }
        } else if (ch == '\\' && ptr[1]) {
            ptr ++;
            ch = ptr[0];
            escaped = true;
        }

        if (!escaped && !template_nesting && ch == sep0) {
            if (sep_len == 1 || !ecs_os_strncmp(ptr, sep, sep_len)) {
                ptr += sep_len;
                break;
            }
        }

        if (buffer) {
            ecs_assert(size > 0, ECS_INTERNAL_ERROR, NULL);
            if (pos >= (size - 1)) {
                if (size == ECS_NAME_BUFFER_LENGTH) { /* stack buffer */
                    char *new_buffer = ecs_os_malloc(size * 2 + 1);
                    ecs_os_memcpy(new_buffer, buffer, size);
                    buffer = new_buffer;
                } else { /* heap buffer */
                    buffer = ecs_os_realloc(buffer, size * 2 + 1);
                }

                size *= 2;
            }

            buffer[pos] = ch;
        }

        pos ++;
    }

    if (!pos && !ptr[0]) {
        return NULL;
    }

    if (buffer) {
        buffer[pos] = '\0';
        *buffer_out = buffer;
        *size_out = size;
    }

    return ptr;
}

static const char* flecs_path_elem_n(
    const char *path,
    const char *sep,
    ecs_size_t sep_len,
    ecs_size_t *len_out)
{
    const char *ptr;
    char ch, sep0 = sep[0];
    int32_t template_nesting = 0;

    for (ptr = path; (ch = *ptr); ptr ++) {
        if (ch == '<') {
            template_nesting ++;
        } else if (ch == '>') {
            if (template_nesting > 0) {
                template_nesting --;
            }
        } else if (!template_nesting && ch == sep0) {
            if (sep_len == 1 || !ecs_os_strncmp(ptr, sep, sep_len)) {
                *len_out = flecs_ito(ecs_size_t, ptr - path);
                return ptr + sep_len;
            }
        }
    }

    *len_out = flecs_ito(ecs_size_t, ptr - path);
    return NULL;
}

static ecs_entity_t flecs_lookup_child_n(
    const ecs_world_t *world,
    ecs_entity_t parent,
    const char *name,
    ecs_size_t length,
    uint64_t hash)
{
    uint64_t value;
    if (flecs_name_to_id(name, length, &value) && value < UINT32_MAX) {
        ecs_entity_t e = flecs_entities_get_alive(world, value);
        if (e) {
            if (parent && !ecs_has_pair(world, e, EcsChildOf, parent)) {
                return 0;
            }

            return e;
        }
    }

    ecs_component_record_t *cr = flecs_components_get(
        world, ecs_childof(parent));
    if (cr) {
        ecs_hashmap_t *index = cr->pair->name_index;
        if (index) {
            return flecs_name_index_find(index, name, length, hash);
        }
    }

    return 0;
}

static bool flecs_is_root_path(
    const char *path,
    const char *prefix)
{
    if (prefix) {
        return !ecs_os_strncmp(path, prefix, ecs_os_strlen(prefix));
    } else {
        return false;
    }
}

static ecs_entity_t flecs_get_parent_from_path(
    const ecs_world_t *world,
    ecs_entity_t parent,
    const char **path_ptr,
    const char *sep,
    const char *prefix,
    bool new_entity,
    bool *error)
{
    ecs_assert(error != NULL, ECS_INTERNAL_ERROR, NULL);

    bool start_from_root = false;
    const char *path = *path_ptr;

    if (flecs_is_root_path(path, prefix)) {
        path += ecs_os_strlen(prefix);
        parent = 0;
        start_from_root = true;
    }

    if (path[0] == '#') {
        ecs_size_t len;
        const char *next = flecs_path_elem_n(
            path, sep, ecs_os_strlen(sep), &len);
        if (!flecs_name_to_id(path, len, &parent) || parent >= UINT32_MAX ||
            (parent && ecs_exists(world, parent) &&
                !(parent = ecs_get_alive(world, parent))))
        {
            *error = true;
            return 0;
        }

        path = next ? next : path + len;
        start_from_root = true;
    }
    
    if (!start_from_root && !parent && new_entity) {
        parent = ecs_get_scope(world);
    }

    *path_ptr = path;

    return parent;
}

void ecs_on_set(EcsIdentifier)(
    ecs_iter_t *it) 
{
    ecs_world_t *world = it->world;
    EcsIdentifier *ptr = ecs_field(it, EcsIdentifier, 0);

    ecs_assert(it->table != NULL, ECS_INTERNAL_ERROR, NULL);

    ecs_entity_t evt = it->event;
    ecs_id_t evt_id = it->event_id;
    ecs_entity_t kind = ECS_PAIR_SECOND(evt_id); /* Name, Symbol, Alias */
    ecs_hashmap_t *index = NULL;
    bool has_parent = false;
    EcsParent *parents = NULL;

    if (kind == EcsSymbol) {
        index = &world->symbols;
    } else if (kind == EcsAlias) {
        index = &world->aliases;
    } else if (kind == EcsName) {
        ecs_assert(it->table != NULL, ECS_INTERNAL_ERROR, NULL);

        if (it->table->flags & EcsTableHasParent) {
            has_parent = true;
            parents = ecs_table_get(world, it->table, EcsParent, it->offset);
        } else {
            ecs_component_record_t *cr = flecs_table_get_childof_cr(
                world, it->table);
            ecs_assert(cr != NULL, ECS_INTERNAL_ERROR, NULL);
            if (evt == EcsOnSet) {
                index = flecs_component_name_index_ensure(world, cr);
            } else {
                index = flecs_component_name_index_get(world, cr);
            }
        }
    }

    int i, count = it->count;

    for (i = 0; i < count; i ++) {
        EcsIdentifier *cur = &ptr[i];
        uint64_t hash;
        ecs_size_t len;
        const char *name = cur->value;
        bool check_rename = false;

        if (kind == EcsName) {
            check_rename = cur->index ||
                !flecs_entity_is_builtin(world, it->entities[i]);

            if (has_parent && (evt == EcsOnSet || cur->index)) {
                ecs_component_record_t *cr = flecs_components_get(
                    world, ecs_childof(parents[i].value));
                ecs_assert(cr != NULL, ECS_INTERNAL_ERROR, NULL);
                index = flecs_component_name_index_ensure(world, cr);
            } else if (has_parent) {
                index = NULL;
            }
        }

        if (cur->index && cur->index != index) {
            /* If index doesn't match up, the value must have been copied from
             * another entity, so reset index & cached index hash */
            cur->index = NULL;
            cur->index_hash = 0;
        }

        if (cur->value && (evt == EcsOnSet)) {
            len = cur->length = ecs_os_strlen(name);
            hash = cur->hash = flecs_hash(name, len);
        } else {
            len = cur->length = 0;
            hash = cur->hash = 0;
            cur->index = NULL;
        }

        /* Validate after updating length, as the error message reads the name
         * of the entity. */
        if (check_rename) {
            flecs_assert_valid(flecs_validate_rename(world, it->entities[i]));
        }

        if (index) {
            uint64_t index_hash = cur->index_hash;
            ecs_entity_t e = it->entities[i];

            if (hash != index_hash) {
                if (index_hash) {
                    flecs_name_index_remove(index, e, index_hash);
                }

                if (hash) {
                    if (kind == EcsSymbol || kind == EcsAlias) {
                        uint64_t existing = flecs_name_index_find(
                            index, name, len, hash);
                        if (existing && existing != e) {
                            ecs_abort(ECS_ALREADY_DEFINED,
                                "conflicting %s '%s' "
                                "(existing = %u, new = %u)",
                                kind == EcsSymbol ? "symbol" : "alias",
                                name, (uint32_t)existing, (uint32_t)e);
                        }
                    }

                    flecs_name_index_ensure(index, e, name, len, hash);
                    cur->index_hash = hash;
                    cur->index = index;
                }
            } else if (hash &&
                !flecs_name_index_update_name(index, e, hash, name) &&
                kind == EcsName)
            {
                flecs_name_index_ensure(index, e, name, len, hash);
                cur->index_hash = hash;
                cur->index = index;
            }
        }
    }
}

static void flecs_reparent_name_index_intern(
    const ecs_entity_t *entities,
    ecs_hashmap_t *src_index,
    ecs_hashmap_t *dst_index,
    EcsIdentifier *names,
    int32_t count) 
{
    int32_t i;
    for (i = 0; i < count; i ++) {
        ecs_entity_t e = entities[i];
        EcsIdentifier *name = &names[i];

        ecs_assert(e != EcsFlecs, ECS_INVALID_OPERATION,
            "cannot reparent flecs root module");
        ecs_assert(e != EcsFlecsCore, ECS_INVALID_OPERATION,
            "cannot reparent flecs.core module");

        uint64_t index_hash = name->index_hash;
        if (index_hash) {
            flecs_name_index_remove(src_index, e, index_hash);
        }
    
        if (dst_index) {
            const char *name_str = name->value;
            if (name_str) {
                if (name->hash == 0) {
                    name->length = ecs_os_strlen(name_str);
                    name->hash = flecs_hash(name_str, name->length);
                }

                ecs_assert(name->hash != 0, ECS_INTERNAL_ERROR, NULL);
        
                flecs_name_index_ensure(
                    dst_index, e, name_str, name->length, name->hash);
                name->index = dst_index;
            }
        }
    }
}

void flecs_reparent_name_index(
    ecs_world_t *world,
    ecs_table_t *dst,
    ecs_table_t *src, 
    int32_t offset,
    int32_t count) 
{
    ecs_assert(dst != NULL, ECS_INTERNAL_ERROR, NULL);
    if (!(dst->flags & EcsTableHasName)) {
        /* If destination table doesn't have a name, we don't need to update the
         * name index. Even if the src table had a name, the on_remove hook for
         * EcsIdentifier will remove the entity from the index. */
        return;
    }

    if (!src) {
        src = &world->store.root;
    }

    ecs_hashmap_t *src_index = flecs_table_get_name_index(world, src);
    ecs_hashmap_t *dst_index = flecs_table_get_name_index(world, dst);
    if (src_index == dst_index) {
        /* Both tables share a name index, so the entry doesn't need to move.
         * Also covers the case where neither table has a name index. */
        return;
    }

    EcsIdentifier *names = ecs_table_get_column(
        dst, dst->name_column, offset);
    ecs_assert(names != NULL, ECS_INTERNAL_ERROR, NULL);

    flecs_reparent_name_index_intern(&ecs_table_entities(dst)[offset],
        src_index, dst_index, names, count);

}

void flecs_unparent_name_index(
    ecs_world_t *world,
    ecs_table_t *src,
    ecs_table_t *dst,
    int32_t offset,
    int32_t count) 
{
    if (!(src->flags & EcsTableHasName)) {
        return;
    }

    if (!dst || !(dst->flags & EcsTableHasName)) {
        /* If destination table doesn't have a name, we don't need to update the
         * name index. Even if the src table had a name, the on_remove hook for
         * EcsIdentifier will remove the entity from the index. */
        return;
    }

    ecs_hashmap_t *src_index = flecs_table_get_name_index(world, src);
    ecs_hashmap_t *dst_index = dst ? flecs_table_get_name_index(world, dst) : NULL;
    ecs_assert(src_index != NULL, ECS_INTERNAL_ERROR, NULL);

    EcsIdentifier *names = ecs_table_get_column(
        src, src->name_column, offset);
    ecs_assert(names != NULL, ECS_INTERNAL_ERROR, NULL);

    flecs_reparent_name_index_intern(&ecs_table_entities(src)[offset],
        src_index, dst_index, names, count);
}

/* Public functions */

void ecs_get_path_w_sep_buf(
    const ecs_world_t *world,
    ecs_entity_t parent,
    ecs_entity_t child,
    const char *sep,
    const char *prefix,
    ecs_strbuf_t *buf,
    bool escape)
{
    ecs_check(world != NULL, ECS_INVALID_PARAMETER, NULL);
    ecs_check(buf != NULL, ECS_INVALID_PARAMETER, NULL);

    world = ecs_get_world(world);
    flecs_check_exclusive_world_access_read(world);

    if (child == EcsWildcard) {
        ecs_strbuf_appendch(buf, '*');
        return;
    }

    if (child == EcsAny) {
        ecs_strbuf_appendch(buf, '_');
        return;
    }

    if (!sep) {
        sep = ".";
    }

    if (!child || parent != child) {
        flecs_path_append(world, parent, child, sep, prefix, buf, escape);
    } else {
        ecs_strbuf_appendstrn(buf, "", 0);
    }

error:
    return;
}

char* ecs_get_path_w_sep(
    const ecs_world_t *world,
    ecs_entity_t parent,
    ecs_entity_t child,
    const char *sep,
    const char *prefix)
{
    ecs_strbuf_t mem, *buf = flecs_strbuf_init(&mem);
    ecs_get_path_w_sep_buf(world, parent, child, sep, prefix, buf, false);
    return ecs_strbuf_get(buf);
}

ecs_entity_t ecs_lookup_child(
    const ecs_world_t *world,
    ecs_entity_t parent,
    const char *name)
{
    ecs_check(world != NULL, ECS_INTERNAL_ERROR, NULL);
    world = ecs_get_world(world);

    return flecs_lookup_child_n(world, parent, name, ecs_os_strlen(name), 0);
error:
    return 0;
}

ecs_entity_t ecs_lookup(
    const ecs_world_t *world,
    const char *path)
{   
    return ecs_lookup_path_w_sep(world, 0, path, ".", NULL, true);
}

ecs_entity_t ecs_lookup_symbol(
    const ecs_world_t *world,
    const char *name,
    bool lookup_as_path,
    bool recursive)
{   
    if (!name) {
        return 0;
    }

    ecs_check(world != NULL, ECS_INTERNAL_ERROR, NULL);
    world = ecs_get_world(world);

    ecs_entity_t e = 0;
    if (lookup_as_path) {
        e = ecs_lookup_path_w_sep(world, 0, name, ".", NULL, recursive);
    }

    if (!e) {
        e = flecs_name_index_find(&world->symbols, name, 0, 0);
    }

    return e;
error:
    return 0;
}

ecs_entity_t ecs_lookup_path_w_sep(
    const ecs_world_t *world,
    ecs_entity_t parent,
    const char *path,
    const char *sep,
    const char *prefix,
    bool recursive)
{
    if (!path) {
        return 0;
    }

    ecs_check(world != NULL, ECS_INTERNAL_ERROR, NULL);
    ecs_check(!parent || ecs_is_valid(world, parent), 
        ECS_INVALID_PARAMETER, NULL);
    const ecs_world_t *stage = world;
    world = ecs_get_world(world);

    ecs_entity_t e = flecs_get_builtin(path);
    if (e) {
        return e;
    }

    e = flecs_name_index_find(&world->aliases, path, 0, 0);
    if (e) {
        return e;
    }

    char buff[ECS_NAME_BUFFER_LENGTH], *elem = buff;
    const char *ptr;
    int32_t size = ECS_NAME_BUFFER_LENGTH;
    ecs_entity_t cur;
    bool lookup_path_search = false;

    const ecs_entity_t *lookup_path = NULL;
    const ecs_entity_t *lookup_path_cur = NULL;

    if (!sep) {
        sep = ".";
    }

    bool error = false;
    parent = flecs_get_parent_from_path(
        stage, parent, &path, sep, prefix, true, &error);
    if (error) {
        return 0;
    }

    if (parent && !(parent = ecs_get_alive(world, parent))) {
        return 0;
    }

    if (!path[0]) {
        return parent;
    }

    if (!sep[0]) {
        return ecs_lookup_child(world, parent, path);
    }

    ecs_size_t sep_len = ecs_os_strlen(sep);
    char sep0 = sep[0];
    bool has_escape = strchr(path, '\\') != NULL;
    ecs_size_t path_len = 0;
    uint64_t path_hash = 0;
    if (!has_escape && !strchr(path, sep0)) {
        path_len = ecs_os_strlen(path);
        path_hash = flecs_hash(path, path_len);
    }

retry:
    cur = parent;
    ptr = path;

    if (path_len) {
        cur = flecs_lookup_child_n(world, cur, path, path_len, path_hash);
        if (!cur) {
            goto tail;
        }
    } else if (!has_escape) {
        while (ptr) {
            ecs_size_t len;
            const char *next = flecs_path_elem_n(ptr, sep, sep_len, &len);
            if (!len && !next) {
                break;
            }

            cur = flecs_lookup_child_n(world, cur, ptr, len, 0);
            if (!cur) {
                goto tail;
            }

            ptr = next;
        }
    } else {
        while ((ptr = flecs_path_elem(ptr, sep, &elem, &size))) {
            cur = ecs_lookup_child(world, cur, elem);
            if (!cur) {
                goto tail;
            }
        }
    }

tail:
    if (!cur && recursive) {
        if (!lookup_path_search) {
            if (parent) {
                parent = ecs_get_target(world, parent, EcsChildOf, 0);
                goto retry;
            } else {
                lookup_path_search = true;
                lookup_path = ecs_get_lookup_path(stage);
                lookup_path_cur = lookup_path;
                while (lookup_path_cur && *lookup_path_cur) {
                    lookup_path_cur ++;
                }
            }
        }

        if (lookup_path_search) {
            if (lookup_path_cur != lookup_path) {
                lookup_path_cur --;
                parent = lookup_path_cur[0];
                goto retry;
            }
        }
    }

    if (elem != buff) {
        ecs_os_free(elem);
    }

    return cur;
error:
    return 0;
}

ecs_entity_t ecs_set_scope(
    ecs_world_t *world,
    ecs_entity_t scope)
{
    ecs_check(world != NULL, ECS_INVALID_PARAMETER, NULL);
    ecs_stage_t *stage = flecs_stage_from_world(&world);

    ecs_entity_t cur = stage->scope;
    stage->scope = scope;

    return cur;
error:
    return 0;
}

ecs_entity_t ecs_get_scope(
    const ecs_world_t *world)
{
    ecs_check(world != NULL, ECS_INVALID_PARAMETER, NULL);
    const ecs_stage_t *stage = flecs_stage_from_readonly_world(world);
    return stage->scope;
error:
    return 0;
}

ecs_entity_t* ecs_set_lookup_path(
    ecs_world_t *world,
    const ecs_entity_t *lookup_path)
{
    ecs_check(world != NULL, ECS_INVALID_PARAMETER, NULL);
    ecs_stage_t *stage = flecs_stage_from_world(&world);

    /* Safe: application owns lookup path */
    ecs_entity_t *cur = ECS_CONST_CAST(ecs_entity_t*, stage->lookup_path);
    stage->lookup_path = lookup_path;

    return cur;
error:
    return NULL;
}

ecs_entity_t* ecs_get_lookup_path(
    const ecs_world_t *world)
{
    ecs_check(world != NULL, ECS_INVALID_PARAMETER, NULL);
    const ecs_stage_t *stage = flecs_stage_from_readonly_world(world);
    /* Safe: application owns lookup path */
    return ECS_CONST_CAST(ecs_entity_t*, stage->lookup_path);
error:
    return NULL;
}

const char* ecs_set_name_prefix(
    ecs_world_t *world,
    const char *prefix)
{
    flecs_poly_assert(world, ecs_world_t);
    const char *old_prefix = world->info.name_prefix;
    world->info.name_prefix = prefix;
    return old_prefix;
}

ecs_entity_t flecs_add_path(
    ecs_world_t *world,
    bool defer_suspend,
    ecs_entity_t parent,
    ecs_entity_t entity,
    const char *name)
{
    ecs_suspend_readonly_state_t srs;
    ecs_world_t *stage_world = world;
    if (defer_suspend) {
        world = flecs_suspend_readonly(world, &srs);
        ecs_assert(world != NULL, ECS_INTERNAL_ERROR, NULL);
    }

    ecs_id_t ids[] = {
        ecs_pair_t(EcsIdentifier, EcsName), ecs_childof(parent)
    };
    int32_t i, count = parent ? 2 : 1;
    ecs_table_t *root = &world->store.root, *table = root;
    bool combine = name && !ecs_is_stage(world) &&
        !(world->flags & EcsWorldReadonly) &&
        (!parent || flecs_entities_is_alive(world, parent)) &&
        (entity ? ecs_get_table(world, entity) == root
                : !flecs_lifecycle_observers_exist(world, EcsOnAdd));
    for (i = 0; combine && i < count; i ++) {
        table = ecs_table_add_id(world, table, ids[i]);
    }

    if (!combine || (table->flags & EcsTableHasOnAdd)) {
        entity = entity ? entity : ecs_new(world);
        if (parent) {
            ecs_add_pair(world, entity, EcsChildOf, parent);
        }
    } else if (entity) {
        flecs_add_ids(world, entity, ids, count);
    } else {
        entity = ecs_new_w_table(world, table);
    }

    ecs_set_name(world, entity, name);

    if (defer_suspend) {
        ecs_stage_t *stage = flecs_stage_from_world(&stage_world);
        flecs_resume_readonly(world, &srs);
        flecs_defer_path(stage, parent, entity, name);
    }

    return entity;
}

ecs_entity_t ecs_add_path_w_sep(
    ecs_world_t *world,
    ecs_entity_t entity,
    ecs_entity_t parent,
    const char *path,
    const char *sep,
    const char *prefix)
{
    ecs_check(world != NULL, ECS_INVALID_PARAMETER, NULL);
    const ecs_world_t *real_world = ecs_get_world(world);

    if (!sep) {
        sep = ".";
    }

    if (!path) {
        if (!entity) {
            entity = ecs_new(world);
        }

        if (parent) {
            ecs_add_pair(world, entity, EcsChildOf, parent);
        }

        return entity;
    }

    bool root_path = flecs_is_root_path(path, prefix);
    bool error = false;
    parent = flecs_get_parent_from_path(
        world, parent, &path, sep, prefix, !entity, &error);
    if (error || ecs_id_is_wildcard(parent)) {
        /* Invalid id */
        ecs_err("invalid identifier: '%s'", path);
        return 0;
    }

    char buff[ECS_NAME_BUFFER_LENGTH];
    const char *ptr = path;
    char *elem = buff;
    int32_t size = ECS_NAME_BUFFER_LENGTH;
    
    /* If we're in deferred/readonly mode suspend it, so that the name index is
     * immediately updated. Without this, we could create multiple entities for
     * the same name in a single command queue. */
    bool suspend_defer = ecs_is_stage(world) &&
        !(real_world->flags & EcsWorldMultiThreaded);
        
    ecs_entity_t cur = parent;
    ecs_entity_t cur_parent = parent;
    int32_t depth = 0;

    if (sep[0]) {
        while ((ptr = flecs_path_elem(ptr, sep, &elem, &size))) {
            if (!elem[0]) {
                if (!depth) {
                    continue; /* Ignore leading separators */
                }

                ecs_err("invalid empty element in path '%s'", path);
                cur = entity = 0;
                break;
            }

            if (++depth > FLECS_DAG_DEPTH_MAX) {
                ecs_err("path '%s' exceeds max hierarchy depth", path);
                cur = entity = 0;
                break;
            }

            ecs_entity_t e = ecs_lookup_child(world, cur, elem);
            if (!e) {
                /* If this is the last entity in the path, use the provided id */
                if (!flecs_path_elem(ptr, sep, NULL, NULL)) {
                    e = entity;
                }

                if (e && !cur && root_path) {
                    ecs_remove_pair(world, e, EcsChildOf, EcsWildcard);
                }

                e = flecs_add_path(world, suspend_defer, cur, e, elem);
            }

            cur_parent = cur;
            cur = e;
        }

        if (entity && (cur != entity)) {
            flecs_add_path(world, suspend_defer, cur_parent, entity,
                depth ? elem : NULL);
            cur = entity;
        }

        if (elem != buff) {
            ecs_os_free(elem);
        }
    } else {
        cur = flecs_add_path(world, suspend_defer, parent, entity, path);
    }

    return cur;
error:
    return 0;
}

ecs_entity_t ecs_new_from_path_w_sep(
    ecs_world_t *world,
    ecs_entity_t parent,
    const char *path,
    const char *sep,
    const char *prefix)
{
    return ecs_add_path_w_sep(world, 0, parent, path, sep, prefix);
}

const char* ecs_get_name(
    const ecs_world_t *world,
    ecs_entity_t entity)
{
    ecs_check(world != NULL, ECS_INVALID_PARAMETER, NULL);
    ecs_check(ecs_is_alive(world, entity), ECS_INVALID_PARAMETER, NULL);

    world = ecs_get_world(world);
    flecs_check_exclusive_world_access_read(world);

    const EcsIdentifier *ptr = flecs_record_get_name(
        flecs_entities_get(world, entity));
    return ptr ? ptr->value : NULL;
error:
    return NULL;
}

const char* ecs_get_symbol(
    const ecs_world_t *world,
    ecs_entity_t entity)
{
    ecs_check(world != NULL, ECS_INVALID_PARAMETER, NULL);
    ecs_check(ecs_is_alive(world, entity), ECS_INVALID_PARAMETER, NULL);

    world = ecs_get_world(world);
    flecs_check_exclusive_world_access_read(world);

    const ecs_record_t *r = flecs_entities_get(world, entity);
    const ecs_component_record_t *cr = flecs_components_get(
        world, ecs_pair_t(EcsIdentifier, EcsSymbol));
    const ecs_table_record_t *tr = cr
        ? flecs_component_get_table(cr, r->table) : NULL;
    const EcsIdentifier *ptr = tr ? ecs_table_get_column(
        r->table, tr->column, ECS_RECORD_TO_ROW(r->row)) : NULL;
    return ptr ? ptr->value : NULL;
error:
    return NULL;
}

ecs_entity_t flecs_set_identifier(
    ecs_world_t *world,
    ecs_entity_t entity,
    ecs_entity_t tag,
    const char *name)
{
    ecs_check(world != NULL, ECS_INVALID_PARAMETER, NULL);
    ecs_check(entity != 0 || name != NULL, ECS_INVALID_PARAMETER, NULL);

    if (!entity) {
        entity = ecs_new(world);
    }

    if (!name) {
        ecs_remove_pair(world, entity, ecs_id(EcsIdentifier), tag);
        return entity;
    }

    EcsIdentifier *ptr = ecs_ensure_pair(world, entity, EcsIdentifier, tag);
    ecs_assert(ptr != NULL, ECS_INTERNAL_ERROR, NULL);

    char *old = ptr->value;
    ptr->value = ecs_os_strdup(name);

    ecs_modified_pair(world, entity, ecs_id(EcsIdentifier), tag);

    /* Free old name after updating name index in on_set handler. */
    ecs_os_free(old);

    return entity;
error:
    return 0;
}

ecs_entity_t ecs_set_name(
    ecs_world_t *world,
    ecs_entity_t entity,
    const char *name)
{
    if (!entity) {
        return ecs_entity(world, {
            .name = name
        });
    }

    bool deferred = ecs_is_stage(world);
    ecs_stage_t *stage = flecs_stage_from_world(&world);
    if (deferred && name) {
        flecs_defer_path(stage, 0, entity, name);
    } else {
        flecs_set_identifier(deferred ? (ecs_world_t*)stage : world,
            entity, EcsName, name);
    }

    return entity;
}

ecs_entity_t ecs_set_symbol(
    ecs_world_t *world,
    ecs_entity_t entity,
    const char *name)
{
    return flecs_set_identifier(world, entity, EcsSymbol, name);
}

void ecs_set_alias(
    ecs_world_t *world,
    ecs_entity_t entity,
    const char *name)
{
    flecs_set_identifier(world, entity, EcsAlias, name);
}
