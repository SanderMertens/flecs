#include <collections.h>

void Stack_setup(void) {
    ecs_os_set_api_defaults();
}

void Stack_shrink_frees_unused_pages(void) {
    ecs_stack_t stack;
    flecs_stack_init(&stack);

    ecs_stack_cursor_t *cursor = flecs_stack_get_cursor(&stack);
    for (int i = 0; i < 10; i ++) {
        flecs_stack_alloc(&stack, FLECS_STACK_PAGE_SIZE / 2, 1);
    }
    flecs_stack_restore_cursor(&stack, cursor);

    int64_t free_count = ecs_stack_allocator_free_count;
    flecs_stack_shrink(&stack);
    test_assert(ecs_stack_allocator_free_count > free_count);

    flecs_stack_fini(&stack);
}

void Stack_shrink_keeps_page_in_use(void) {
    ecs_stack_t stack;
    flecs_stack_init(&stack);

    ecs_stack_cursor_t *cursor = flecs_stack_get_cursor(&stack);
    char *values[10];
    for (int i = 0; i < 10; i ++) {
        values[i] = flecs_stack_alloc(&stack, FLECS_STACK_PAGE_SIZE / 2, 1);
        values[i][0] = (char)i;
    }

    int64_t free_count = ecs_stack_allocator_free_count;
    flecs_stack_shrink(&stack);
    test_assert(ecs_stack_allocator_free_count == free_count);
    for (int i = 0; i < 10; i ++) {
        test_int(values[i][0], i);
    }

    flecs_stack_restore_cursor(&stack, cursor);
    flecs_stack_fini(&stack);
}
