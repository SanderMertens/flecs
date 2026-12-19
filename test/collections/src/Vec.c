#include <collections.h>

static ecs_size_t vec_alloc_size;
static int64_t vec_alloc_data[8];

static void* vec_test_malloc(ecs_size_t size) {
    vec_alloc_size = size;
    return vec_alloc_data;
}

static void* vec_test_realloc(void *ptr, ecs_size_t size) {
    (void)ptr;
    vec_alloc_size = size;
    return vec_alloc_data;
}

static void vec_test_free(void *ptr) {
    (void)ptr;
}

static void vec_install_test_alloc(void) {
    ecs_os_set_api_defaults();
    ecs_os_api_t os_api = ecs_os_api;
    os_api.malloc_ = vec_test_malloc;
    os_api.realloc_ = vec_test_realloc;
    os_api.free_ = vec_test_free;
    ecs_os_set_api(&os_api);
    vec_alloc_size = 0;
}

void Vec_setup(void) {
    ecs_os_set_api_defaults();
}

void Vec_set_size_large_elem_count(void) {
    vec_install_test_alloc();

    ecs_vec_t v;
    ecs_vec_init(NULL, &v, 56, 0);

    ecs_vec_set_size(NULL, &v, 56, (1 << 25) + 1);

    test_assert(vec_alloc_size > 0);
    test_assert(v.size >= (1 << 25) + 1);
    test_int(vec_alloc_size, 56 * v.size);

    ecs_vec_fini(NULL, &v, 56);

    ecs_os_set_api_defaults();
}

void Vec_set_size_elem_count_out_of_range(void) {
    install_test_abort();

    ecs_vec_t v;
    ecs_vec_init(NULL, &v, 1 << 22, 0);

    test_expect_abort();
    ecs_vec_set_size(NULL, &v, 1 << 22, 1024);
}

static void vec_noop_ctor(void *ptr, int32_t count, const ecs_type_info_t *ti) {
    (void)ptr; (void)count; (void)ti;
}

void Vec_set_count_w_type_info_size_overflow(void) {
    vec_install_test_alloc();
    ecs_os_api.abort_ = test_abort;
    ecs_log_set_level(-5);

    ecs_type_info_t ti = {
        .size = 16, .alignment = 8, .hooks.ctor = vec_noop_ctor
    };

    ecs_vec_t v;
    ecs_vec_init(NULL, &v, 16, 0);

    test_expect_abort();
    ecs_vec_set_count_w_type_info(NULL, &v, 16, 1 << 28, &ti);
}

void Vec_copy_zero_initialized(void) {
    ecs_vec_t v = {0};

    ecs_vec_t copy = ecs_vec_copy_t(NULL, &v, int32_t);
    test_int(ecs_vec_count(&copy), 0);
    test_assert(ecs_vec_first(&copy) == NULL);

    ecs_vec_fini_t(NULL, &copy, int32_t);
}
