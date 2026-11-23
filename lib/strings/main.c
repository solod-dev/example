// A string is a read-only view into a byte array.
// It has a pointer to the bytes and a length.
// A string is not null-terminated, so it can contain null bytes.
#include <stdio.h>

#include "so/builtin/builtin.h"

int main(void) {
    // Create a string from a string literal.
    so_string s1 = so_str("Hello, world!");
    printf("s1 = %.*s\n", (int)s1.len, (const char*)s1.ptr);

    // Create a string from a C string. The result is a view,
    // not a copy, so the C string must outlive it.
    const char* cstr = "Hello, C string!";
    so_string s2 = so_string_from_cstr(cstr);
    printf("s2 = %.*s\n", (int)s2.len, (const char*)s2.ptr);

    // Compare two strings for equality.
    if (so_string_eq(s1, s2)) {
        printf("s1 and s2 are equal\n");
    } else {
        printf("s1 and s2 are not equal\n");
    }

    // Slice a string.
    so_string s3 = so_string_slice(s1, 7, 12);  // "world"
    printf("s3 = %.*s\n", (int)s3.len, (const char*)s3.ptr);

    // All these strings point to static data (string literals),
    // so there is nothing to free.
    //
    // If a string is heap-allocated, free it explicitly
    // with mem_delete_string (see the lib/mem example).
}
