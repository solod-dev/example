// A string is a read-only view into a byte array.
// It has a pointer to the underlying data and a length.
// A string is not null-terminated, so it can contain null bytes.
#include <stdio.h>

#include "so/builtin/builtin.h"
#include "so/mem/mem.h"
#include "so/strings/strings.h"

static void basic(void) {
    // Create a string from a string literal.
    so_string s1 = so_str("Hello, world!");
    printf("s1 = %.*s\n", (int)s1.len, (const char*)s1.data);

    // Create a string from a C string. The result is a view,
    // not a copy, so the C string must outlive it.
    const char* cstr = "Hello, C string!";
    so_string s2 = so_string_from_cstr(cstr);
    printf("s2 = %.*s\n", (int)s2.len, (const char*)s2.data);

    // Read an individual byte directly.
    so_byte ch = s1.data[1];
    printf("s1[1] = %c\n", ch);
    // Or through the bound-checked so_at function.
    so_byte ch2 = so_at(s1, 1);
    printf("s1[1] = %c\n", ch2);
    // Strings are read-only. Changing a string is a compile-time error.
    // s1.data[1] = 'a';  // error: expression must be a modifiable lvalue

    // Compare two strings for equality.
    if (so_string_eq(s1, s2)) {
        printf("s1 and s2 are equal\n");
    } else {
        printf("s1 and s2 are not equal\n");
    }

    // Slice a string.
    so_string s3 = so_string_slice(s1, 7, 12);  // "world"
    printf("s3 = %.*s\n", (int)s3.len, (const char*)s3.data);

    // All these strings point to static data (string literals),
    // so there is nothing to free.
}

static void operations(void) {
    // The strings package provides common string manipulation functions.
    bool contains = strings_contains(so_str("hello world"), so_str("world"));
    printf("contains = %s\n", contains ? "true" : "false");

    so_int count = strings_count(so_str("hello world"), so_str("l"));
    printf("count = %td\n", count);

    bool has_prefix = strings_has_prefix(so_str("hello world"), so_str("hello"));
    printf("has_prefix = %s\n", has_prefix ? "true" : "false");

    so_int index = strings_index(so_str("hello world"), so_str("world"));
    printf("index = %td\n", index);

    // Iterate over the runes in a string.
    so_int i = 0;
    so_rune r = 0;
    so_string s = so_str("hi 世界");
    strings_rune_seq rune_it = strings_runes_seq(s);
    while (strings_rune_seq_next(&rune_it, &i, &r)) {
        printf("rune at index %td = U+%04X\n", i, r);
    }

    // Some functions allocate memory for the result.
    // Make sure to free it when done.
    mem_allocator* a = &mem_system;
    so_string replaced = strings_replace_all(a, so_str("hello"), so_str("l"), so_str("L"));
    printf("replaced = %.*s\n", (int)replaced.len, (const char*)replaced.data);
    mem_delete_string(a, replaced);

    // Some functions return a string iterator.
    strings_seq it = strings_split_seq(so_str("a,b,c"), so_str(","));
    so_string part;
    while (strings_seq_next(&it, &part)) {
        printf("part = %.*s\n", (int)part.len, (const char*)part.data);
    }
    // The iterator does not own the underlying string,
    // so there is nothing to free.

    so_string lowered = strings_to_lower(a, so_str("Hello, World!"));
    printf("lowered = %.*s\n", (int)lowered.len, (const char*)lowered.data);
    mem_delete_string(a, lowered);
}

int main(void) {
    basic();
    operations();
}
