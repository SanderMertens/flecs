
/* A friendly warning from bake.test
 * ----------------------------------------------------------------------------
 * This file is generated. To add/remove testcases modify the 'project.json' of
 * the test project. ANY CHANGE TO THIS FILE IS LOST AFTER (RE)BUILDING!
 * ----------------------------------------------------------------------------
 */

#include <collections.h>

// Testsuite 'Map'
void Map_setup(void);
void Map_count(void);
void Map_count_empty(void);
void Map_set_overwrite(void);
void Map_set_rehash(void);
void Map_get(void);
void Map_get_all(void);
void Map_get_empty(void);
void Map_get_unknown(void);
void Map_get_0_from_empty(void);
void Map_get_0_from_populated(void);
void Map_get_0_after_insert(void);
void Map_get_0_after_ensure(void);
void Map_iter(void);
void Map_iter_empty(void);
void Map_iter_null(void);
void Map_remove(void);
void Map_remove_empty(void);
void Map_remove_unknown(void);
void Map_remove_twice(void);
void Map_clear_empty(void);
void Map_clear_populated(void);
void Map_clear_empty_twice(void);
void Map_clear_populated_twice(void);
void Map_populate_after_clear(void);
void Map_randomized_insert(void);
void Map_randomized_remove(void);
void Map_randomized_insert_large(void);
void Map_randomized_remove_large(void);
void Map_randomized_after_clear(void);
void Map_hashmap_iter_terminates(void);

// Testsuite 'Sparse'
void Sparse_setup(void);
void Sparse_add_1(void);
void Sparse_add_n(void);
void Sparse_remove(void);
void Sparse_remove_first(void);
void Sparse_remove_last(void);
void Sparse_remove_all(void);
void Sparse_remove_all_n_chunks(void);
void Sparse_clear_1(void);
void Sparse_clear_empty(void);
void Sparse_clear_n(void);
void Sparse_clear_n_chunks(void);
void Sparse_add_after_clear(void);
void Sparse_create_delete(void);
void Sparse_create_delete_2(void);
void Sparse_count_of_null(void);
void Sparse_try_low_after_ensure_high(void);
void Sparse_is_alive_low_after_ensure_high(void);
void Sparse_remove_low_after_ensure_high(void);
void Sparse_recreate_pages_after_shrink(void);
void Sparse_ensure_removed_after_shrink(void);
void Sparse_create_low_page_after_high(void);
void Sparse_bitset_negative_index(void);

// Testsuite 'Strbuf'
void Strbuf_setup(void);
void Strbuf_append(void);
void Strbuf_appendstr(void);
void Strbuf_appendstrn(void);
void Strbuf_appendstr_null(void);
void Strbuf_append_list(void);
void Strbuf_append_nested_list(void);
void Strbuf_large_str(void);
void Strbuf_empty_str(void);
void Strbuf_reset(void);
void Strbuf_merge(void);
void Strbuf_merge_empty(void);
void Strbuf_merge_heap_unterminated(void);
void Strbuf_append_char(void);
void Strbuf_append_511_chars(void);
void Strbuf_append_512_chars(void);
void Strbuf_append_513_chars(void);
void Strbuf_append_1023_chars(void);
void Strbuf_append_1024_chars(void);
void Strbuf_append_1025_chars(void);
void Strbuf_append_2047_chars(void);
void Strbuf_append_2048_chars(void);
void Strbuf_append_2049_chars(void);
void Strbuf_append_511_str(void);
void Strbuf_append_512_str(void);
void Strbuf_append_513_str(void);
void Strbuf_append_1023_str(void);
void Strbuf_append_1024_str(void);
void Strbuf_append_1025_str(void);
void Strbuf_append_2047_str(void);
void Strbuf_append_2048_str(void);
void Strbuf_append_2049_str(void);
void Strbuf_append_flt(void);
void Strbuf_append_nan(void);
void Strbuf_append_inf(void);
void Strbuf_append_nan_delim(void);
void Strbuf_append_inf_delim(void);
void Strbuf_append_int64_min(void);
void Strbuf_append_flt_2_pow_63(void);
void Strbuf_append_flt_shortest(void);
void Strbuf_append_flt_small(void);
void Strbuf_append_flt_large(void);
void Strbuf_append_flt_negative(void);
void Strbuf_append_flt_negative_zero(void);
void Strbuf_append_flt_exp_delim(void);
void Strbuf_grow_alloc_fails(void);
void Strbuf_grow_past_1gb(void);
void Strbuf_list_push_deeper_than_32(void);

// Testsuite 'Allocator'
void Allocator_setup(void);
void Allocator_init_fini_empty(void);

// Testsuite 'Vec'
void Vec_setup(void);
void Vec_set_size_large_elem_count(void);
void Vec_set_size_elem_count_out_of_range(void);
void Vec_set_count_w_type_info_size_overflow(void);
void Vec_copy_zero_initialized(void);

// Testsuite 'Stack'
void Stack_setup(void);
void Stack_shrink_frees_unused_pages(void);
void Stack_shrink_keeps_page_in_use(void);

bake_test_case Map_testcases[] = {
    {
        "count",
        Map_count
    },
    {
        "count_empty",
        Map_count_empty
    },
    {
        "set_overwrite",
        Map_set_overwrite
    },
    {
        "set_rehash",
        Map_set_rehash
    },
    {
        "get",
        Map_get
    },
    {
        "get_all",
        Map_get_all
    },
    {
        "get_empty",
        Map_get_empty
    },
    {
        "get_unknown",
        Map_get_unknown
    },
    {
        "get_0_from_empty",
        Map_get_0_from_empty
    },
    {
        "get_0_from_populated",
        Map_get_0_from_populated
    },
    {
        "get_0_after_insert",
        Map_get_0_after_insert
    },
    {
        "get_0_after_ensure",
        Map_get_0_after_ensure
    },
    {
        "iter",
        Map_iter
    },
    {
        "iter_empty",
        Map_iter_empty
    },
    {
        "iter_null",
        Map_iter_null
    },
    {
        "remove",
        Map_remove
    },
    {
        "remove_empty",
        Map_remove_empty
    },
    {
        "remove_unknown",
        Map_remove_unknown
    },
    {
        "remove_twice",
        Map_remove_twice
    },
    {
        "clear_empty",
        Map_clear_empty
    },
    {
        "clear_populated",
        Map_clear_populated
    },
    {
        "clear_empty_twice",
        Map_clear_empty_twice
    },
    {
        "clear_populated_twice",
        Map_clear_populated_twice
    },
    {
        "populate_after_clear",
        Map_populate_after_clear
    },
    {
        "randomized_insert",
        Map_randomized_insert
    },
    {
        "randomized_remove",
        Map_randomized_remove
    },
    {
        "randomized_insert_large",
        Map_randomized_insert_large
    },
    {
        "randomized_remove_large",
        Map_randomized_remove_large
    },
    {
        "randomized_after_clear",
        Map_randomized_after_clear
    },
    {
        "hashmap_iter_terminates",
        Map_hashmap_iter_terminates
    }
};

bake_test_case Sparse_testcases[] = {
    {
        "add_1",
        Sparse_add_1
    },
    {
        "add_n",
        Sparse_add_n
    },
    {
        "remove",
        Sparse_remove
    },
    {
        "remove_first",
        Sparse_remove_first
    },
    {
        "remove_last",
        Sparse_remove_last
    },
    {
        "remove_all",
        Sparse_remove_all
    },
    {
        "remove_all_n_chunks",
        Sparse_remove_all_n_chunks
    },
    {
        "clear_1",
        Sparse_clear_1
    },
    {
        "clear_empty",
        Sparse_clear_empty
    },
    {
        "clear_n",
        Sparse_clear_n
    },
    {
        "clear_n_chunks",
        Sparse_clear_n_chunks
    },
    {
        "add_after_clear",
        Sparse_add_after_clear
    },
    {
        "create_delete",
        Sparse_create_delete
    },
    {
        "create_delete_2",
        Sparse_create_delete_2
    },
    {
        "count_of_null",
        Sparse_count_of_null
    },
    {
        "try_low_after_ensure_high",
        Sparse_try_low_after_ensure_high
    },
    {
        "is_alive_low_after_ensure_high",
        Sparse_is_alive_low_after_ensure_high
    },
    {
        "remove_low_after_ensure_high",
        Sparse_remove_low_after_ensure_high
    },
    {
        "recreate_pages_after_shrink",
        Sparse_recreate_pages_after_shrink
    },
    {
        "ensure_removed_after_shrink",
        Sparse_ensure_removed_after_shrink
    },
    {
        "create_low_page_after_high",
        Sparse_create_low_page_after_high
    },
    {
        "bitset_negative_index",
        Sparse_bitset_negative_index
    }
};

bake_test_case Strbuf_testcases[] = {
    {
        "append",
        Strbuf_append
    },
    {
        "appendstr",
        Strbuf_appendstr
    },
    {
        "appendstrn",
        Strbuf_appendstrn
    },
    {
        "appendstr_null",
        Strbuf_appendstr_null
    },
    {
        "append_list",
        Strbuf_append_list
    },
    {
        "append_nested_list",
        Strbuf_append_nested_list
    },
    {
        "large_str",
        Strbuf_large_str
    },
    {
        "empty_str",
        Strbuf_empty_str
    },
    {
        "reset",
        Strbuf_reset
    },
    {
        "merge",
        Strbuf_merge
    },
    {
        "merge_empty",
        Strbuf_merge_empty
    },
    {
        "merge_heap_unterminated",
        Strbuf_merge_heap_unterminated
    },
    {
        "append_char",
        Strbuf_append_char
    },
    {
        "append_511_chars",
        Strbuf_append_511_chars
    },
    {
        "append_512_chars",
        Strbuf_append_512_chars
    },
    {
        "append_513_chars",
        Strbuf_append_513_chars
    },
    {
        "append_1023_chars",
        Strbuf_append_1023_chars
    },
    {
        "append_1024_chars",
        Strbuf_append_1024_chars
    },
    {
        "append_1025_chars",
        Strbuf_append_1025_chars
    },
    {
        "append_2047_chars",
        Strbuf_append_2047_chars
    },
    {
        "append_2048_chars",
        Strbuf_append_2048_chars
    },
    {
        "append_2049_chars",
        Strbuf_append_2049_chars
    },
    {
        "append_511_str",
        Strbuf_append_511_str
    },
    {
        "append_512_str",
        Strbuf_append_512_str
    },
    {
        "append_513_str",
        Strbuf_append_513_str
    },
    {
        "append_1023_str",
        Strbuf_append_1023_str
    },
    {
        "append_1024_str",
        Strbuf_append_1024_str
    },
    {
        "append_1025_str",
        Strbuf_append_1025_str
    },
    {
        "append_2047_str",
        Strbuf_append_2047_str
    },
    {
        "append_2048_str",
        Strbuf_append_2048_str
    },
    {
        "append_2049_str",
        Strbuf_append_2049_str
    },
    {
        "append_flt",
        Strbuf_append_flt
    },
    {
        "append_nan",
        Strbuf_append_nan
    },
    {
        "append_inf",
        Strbuf_append_inf
    },
    {
        "append_nan_delim",
        Strbuf_append_nan_delim
    },
    {
        "append_inf_delim",
        Strbuf_append_inf_delim
    },
    {
        "append_int64_min",
        Strbuf_append_int64_min
    },
    {
        "append_flt_2_pow_63",
        Strbuf_append_flt_2_pow_63
    },
    {
        "append_flt_shortest",
        Strbuf_append_flt_shortest
    },
    {
        "append_flt_small",
        Strbuf_append_flt_small
    },
    {
        "append_flt_large",
        Strbuf_append_flt_large
    },
    {
        "append_flt_negative",
        Strbuf_append_flt_negative
    },
    {
        "append_flt_negative_zero",
        Strbuf_append_flt_negative_zero
    },
    {
        "append_flt_exp_delim",
        Strbuf_append_flt_exp_delim
    },
    {
        "grow_alloc_fails",
        Strbuf_grow_alloc_fails
    },
    {
        "grow_past_1gb",
        Strbuf_grow_past_1gb
    },
    {
        "list_push_deeper_than_32",
        Strbuf_list_push_deeper_than_32
    }
};

bake_test_case Allocator_testcases[] = {
    {
        "init_fini_empty",
        Allocator_init_fini_empty
    }
};

bake_test_case Vec_testcases[] = {
    {
        "set_size_large_elem_count",
        Vec_set_size_large_elem_count
    },
    {
        "set_size_elem_count_out_of_range",
        Vec_set_size_elem_count_out_of_range
    },
    {
        "set_count_w_type_info_size_overflow",
        Vec_set_count_w_type_info_size_overflow
    },
    {
        "copy_zero_initialized",
        Vec_copy_zero_initialized
    }
};

bake_test_case Stack_testcases[] = {
    {
        "shrink_frees_unused_pages",
        Stack_shrink_frees_unused_pages
    },
    {
        "shrink_keeps_page_in_use",
        Stack_shrink_keeps_page_in_use
    }
};

static bake_test_suite suites[] = {
    {
        "Map",
        Map_setup,
        NULL,
        30,
        Map_testcases
    },
    {
        "Sparse",
        Sparse_setup,
        NULL,
        22,
        Sparse_testcases
    },
    {
        "Strbuf",
        Strbuf_setup,
        NULL,
        47,
        Strbuf_testcases
    },
    {
        "Allocator",
        Allocator_setup,
        NULL,
        1,
        Allocator_testcases
    },
    {
        "Vec",
        Vec_setup,
        NULL,
        4,
        Vec_testcases
    },
    {
        "Stack",
        Stack_setup,
        NULL,
        2,
        Stack_testcases
    }
};

int main(int argc, char *argv[]) {
    return bake_test_run("collections", argc, argv, suites, 6);
}
