// A slice is a view into an array.
// It has a pointer to the underlying data, a length (the number
// of elements in the slice), and a capacity (the maximum number
// of elements the slice can hold).
#include <stdint.h>
#include <stdio.h>

#include "so/builtin/builtin.h"
#include "so/bytes/bytes.h"
#include "so/mem/mem.h"

// Define a type for a slice of int32_t named i32s.
so_define_slice(i32s, int32_t);

// The only predefined slice types are:
// - so_bytes - a slice of so_byte (uint8_t).
// - so_strings - a slice of so_string (see the lib/strings example).

static void basic(void) {
    // Create a slice backed by an array of four int32_t elements.
    int32_t arr[4] = {0};
    i32s s = so_slice_from_array(i32s, arr);  // len=4, cap=4

    // Reslice the slice to have length 0, so we can append to it.
    s = so_slice(s, 0, 0);  // len=0, cap=4

    // You can also create an 0-length slice directly from the array:
    i32s empty = {.data = arr, .cap = so_countof(arr)};  // len=0, cap=4
    printf("empty.len = %td, empty.cap = %td\n", empty.len, empty.cap);

    // Append some elements to the slice.
    s = so_append(s, 1);
    s = so_append(s, 2, 3);

    // The slice now has length 3 and capacity 4,
    // and the underlying array contains [1, 2, 3, 0].
    printf("s.len = %td, s.cap = %td\n", s.len, s.cap);
    printf("arr = [%d, %d, %d, %d]\n", arr[0], arr[1], arr[2], arr[3]);

    // Read or change an individual element directly.
    s.data[2] = 4;
    printf("s[2] = %d\n", s.data[2]);
    // Or through the bound-checked so_at function.
    so_at(s, 2) = 5;
    printf("s[2] = %d\n", so_at(s, 2));

    // Create a subslice that contains the first two elements.
    i32s t = so_slice(s, 0, 2);
    printf("t.len = %td, t.cap = %td\n", t.len, t.cap);
    // t shares the array with s, and it has free capacity (cap > len),
    // so appending to t overwrites s[2] instead of panicking:
    t = so_append(t, 9);  // arr = [1, 2, 9, 0]

    // To append elements of a slice to another slice, use so_extend:
    i32s s1 = so_slice(s, 0, 2);  // s1 = [1, 2]
    i32s s2 = so_slice(s, 0, 2);  // s2 = [1, 2]
    s = so_extend(s1, s2);        // s = [1, 2, 1, 2]

    printf("s.len = %td, s.cap = %td\n", s.len, s.cap);
    printf("arr = [%d, %d, %d, %d]\n", arr[0], arr[1], arr[2], arr[3]);

    // so_append and so_extend never allocate. Now s is full
    // (len == cap), so appending to it will panic:
    // s = so_append(s, 5); // panic: so_append: out of capacity

    // All these slices view a stack-allocated array, so they are
    // automatically freed when it goes out of scope.
}

static void heap(void) {
    // Some functions return a slice with an allocated backing array.
    // Make sure to free it when done.
    mem_allocator* a = &mem_system;
    so_byte arr[4] = {'a', 'b', 'c', 'd'};
    so_bytes s = so_slice_from_array(so_bytes, arr);
    so_bytes c = bytes_clone(a, s);  // allocates
    printf("c[0]=%c, c[1]=%c, c[2]=%c, c[3]=%c\n",
           c.data[0], c.data[1], c.data[2], c.data[3]);
    mem_delete_slice(a, c);
}

int main(void) {
    basic();
    heap();
}
