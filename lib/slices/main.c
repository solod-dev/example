// A slice is a view into an array.
// It has a pointer to the array, a length (the number of elements in the slice),
// and a capacity (the maximum number of elements the slice can hold).
#include <stdint.h>
#include <stdio.h>

#include "so/builtin/builtin.h"

// Define a type for a slice of int32_t named i32s.
so_define_slice(i32s, int32_t);

// The only predefined slice types are so_bytes and so_strings.
//  so_define_slice(so_bytes, so_byte);
//  so_define_slice(so_strings, so_string);
// where so_byte is a typedef for uint8_t.

int main(void) {
    // Create a slice backed by an array of 4 int32_t elements.
    int32_t arr[4] = {0};
    i32s s = so_from_array(i32s, arr);  // len=4, cap=4
    // Reslice the slice to have length 0, so we can append to it.
    s = so_slice(s, 0, 0);  // len=0, cap=4

    // Append some elements to the slice.
    s = so_append(s, 1);
    s = so_append(s, 2, 3);

    // The slice now has length 3 and capacity 4,
    // and the underlying array contains [1, 2, 3, 0].
    printf("s.len = %td, s.cap = %td\n", s.len, s.cap);
    printf("arr = [%d, %d, %d, %d]\n", arr[0], arr[1], arr[2], arr[3]);

    // Create a subslice that contains the first two elements.
    i32s t = so_slice(s, 0, 2);
    printf("t.len = %td, t.cap = %td\n", t.len, t.cap);

    // To append elements of a slice to another slice, use so_extend:
    i32s s1 = so_slice(s, 0, 2);  // s1 = [1, 2]
    i32s s2 = so_slice(s, 0, 2);  // s2 = [1, 2]
    s = so_extend(s1, s2);        // s = [1, 2, 1, 2]

    printf("s.len = %td, s.cap = %td\n", s.len, s.cap);
    printf("arr = [%d, %d, %d, %d]\n", arr[0], arr[1], arr[2], arr[3]);

    // Now s is full (len == cap), so appending to it will panic.
    // so_append and so_extend never allocate:
    // s = so_append(s, 5); // panic: so_append: out of capacity

    // All these slices view a stack-allocated array, so they are
    // automatically freed when it goes out of scope.
    //
    // If a slice is heap-allocated, free it explicitly
    // with mem_delete_slice (see the lib/mem example).
}
