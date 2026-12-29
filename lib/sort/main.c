// The slices package implements sorting for ordered built-in
// and user-defined types. This example is for built-ins.

#include "so/fmt/fmt.h"
#include "so/slices/slices.h"

so_define_slice(ints, so_int);

int main(void) {
    // Sorting functions work for any ordered built-in type
    // (integer types, float, double, and so_string; see the cmp package).
    so_string sbuf[] = {so_str("c"), so_str("a"), so_str("b")};
    so_strings strs = so_make_slice(so_strings, sbuf);
    slices_sort(strs);
    fmt_printf("Strings: [%s %s %s]\n",
               fmt_str(so_at(strs, 0)), fmt_str(so_at(strs, 1)),
               fmt_str(so_at(strs, 2)));

    // Sort integers.
    so_int ibuf[] = {7, 2, 4};
    ints nums = so_make_slice(ints, ibuf);
    slices_sort(nums);
    fmt_printf("Ints: [%d %d %d]\n",
               fmt_int(so_at(nums, 0)), fmt_int(so_at(nums, 1)),
               fmt_int(so_at(nums, 2)));

    // Check if a slice is already in sorted order.
    if (slices_is_sorted(nums)) {
        fmt_println(fmt_cstr("Sorted!"));
    } else {
        fmt_println(fmt_cstr("Not sorted :("));
    }
}
