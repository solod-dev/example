// The slices package provides various functions useful
// with slices of any type, including sorting and searching.

#include "so/builtin/builtin.h"
#include "so/cmp/cmp.h"
#include "so/fmt/fmt.h"
#include "so/slices/slices.h"
#include "so/mem/mem.h"

// declare an integer slice type.
// so_define_slice(name, element_type)
so_define_slice(ints, so_int);

// cmp_int_desc is a comparison function for sorting ints in descending order.
static int cmp_int_desc(const void* a, const void* b) {
    return cmp_compare(*(const so_int*)b, *(const so_int*)a);
}

int main(void) {
    // Allocate a slice on the heap.
    // mem_make_slice(allocator, slice_type, slice_len, slice_cap)
    mem_allocator* a = &mem_system;          // malloc/free
    ints s = mem_make_slice(a, ints, 4, 4);  // len = cap = 4
    for (so_int i = 0; i < s.len; i++) {
        so_at(s, i) = (s.len - i) * 10;
    }
    fmt_printf("s = [%d %d %d %d]\n",
               fmt_int(so_at(s, 0)), fmt_int(so_at(s, 1)),
               fmt_int(so_at(s, 2)), fmt_int(so_at(s, 3)));
    fmt_printf("s.len = %d, s.cap = %d\n", fmt_int(s.len), fmt_int(s.cap));

    // slices_append grows a heap-allocated slice.
    // It automatically reallocates as necessary.
    s = slices_append(a, s, 50, 60);
    fmt_printf("s[4] = %d, s[5] = %d\n", fmt_int(so_at(s, 4)), fmt_int(so_at(s, 5)));
    fmt_printf("s.len = %d, s.cap = %d\n", fmt_int(s.len), fmt_int(s.cap));

    // slices_extend appends all elements from another slice.
    // Also reallocates as necessary.
    ints other = mem_make_slice(a, ints, 2, 2);
    so_at(other, 0) = 70;
    so_at(other, 1) = 80;
    s = slices_extend(a, s, other);
    fmt_printf("s[6] = %d, s[7] = %d\n", fmt_int(so_at(s, 6)), fmt_int(so_at(s, 7)));
    fmt_printf("s.len = %d, s.cap = %d\n", fmt_int(s.len), fmt_int(s.cap));

    // slices_contains checks whether a value is in the slice.
    fmt_printf("s contains 30 = %t\n", fmt_bool(slices_contains(s, 30)));
    fmt_printf("s contains 99 = %t\n", fmt_bool(slices_contains(s, 99)));

    // slices_index returns the index of the first occurrence, or -1.
    fmt_printf("s index of 30 = %d\n", fmt_int(slices_index(s, 30)));
    fmt_printf("s index of 99 = %d\n", fmt_int(slices_index(s, 99)));

    // slices_clone creates a shallow copy of a slice.
    ints clone = slices_clone(a, s);
    fmt_printf("s[2] = %d, clone[2] = %d\n", fmt_int(so_at(s, 2)), fmt_int(so_at(clone, 2)));

    // slices_equal checks whether two slices have the same elements.
    fmt_printf("s == clone? %t\n", fmt_bool(slices_equal(s, clone)));

    // slices_min and slices_max return the smallest/largest element.
    fmt_printf("min(s) = %d\n", fmt_int(slices_min(s)));
    fmt_printf("max(s) = %d\n", fmt_int(slices_max(s)));

    // slices_sort sorts a slice of ordered types in ascending order.
    slices_sort(s);
    fmt_printf("s asc = [%d %d %d %d ...]\n",
               fmt_int(so_at(s, 0)), fmt_int(so_at(s, 1)),
               fmt_int(so_at(s, 2)), fmt_int(so_at(s, 3)));

    // slices_sort_func sorts with a custom comparison function.
    // Here we sort in descending order using the function defined above.
    slices_sort_func(s, cmp_int_desc);
    fmt_printf("s desc = [%d %d %d %d ...]\n",
               fmt_int(so_at(s, 0)), fmt_int(so_at(s, 1)),
               fmt_int(so_at(s, 2)), fmt_int(so_at(s, 3)));

    // Release the allocated memory.
    mem_delete_slice(a, clone);
    mem_delete_slice(a, other);
    mem_delete_slice(a, s);
}
