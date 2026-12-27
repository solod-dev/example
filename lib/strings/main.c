// The strings package provides common string manipulation functions.

#include "so/builtin/builtin.h"
#include "so/fmt/fmt.h"
#include "so/mem/mem.h"
#include "so/strings/strings.h"

int main(void) {
    so_string s1 = so_str("hello world");
    fmt_printf("'%s':\n", fmt_str(s1));

    bool contains = strings_contains(s1, so_str("world"));
    fmt_printf("  contains 'world' = %t\n", fmt_bool(contains));

    so_int count = strings_count(s1, so_str("l"));
    fmt_printf("  count 'l' = %d\n", fmt_int(count));

    bool has_prefix = strings_has_prefix(s1, so_str("hello"));
    fmt_printf("  has prefix 'hello' = %t\n", fmt_bool(has_prefix));

    so_int index = strings_index(s1, so_str("world"));
    fmt_printf("  index of 'world' = %d\n", fmt_int(index));

    so_string s2 = so_str("hi 世界");
    fmt_printf("'%s' runes:\n", fmt_str(s2));

    // Iterate over the runes in a string.
    so_int i = 0;
    so_rune r = 0;
    strings_rune_seq rune_it = strings_runes_seq(s2);
    while (strings_rune_seq_next(&rune_it, &i, &r)) {
        fmt_printf("  at index %d = %c (%U)\n", fmt_int(i), fmt_int(r), fmt_int(r));
    }

    // Some functions allocate memory for the result.
    // Make sure to free it when done.
    mem_allocator* a = &mem_system;
    so_string replaced = strings_replace_all(a, so_str("hello"), so_str("l"), so_str("L"));
    fmt_printf("'hello' with l->L = '%s'\n", fmt_str(replaced));
    mem_delete_string(a, replaced);

    // Some functions return a string iterator.
    strings_seq it = strings_split_seq(so_str("a,b,c"), so_str(","));
    so_string part;
    fmt_printf("split '%s':\n", fmt_cstr("a,b,c"));
    while (strings_seq_next(&it, &part)) {
        fmt_printf("  part = %s\n", fmt_str(part));
    }
    // The iterator does not own the underlying string,
    // so there is nothing to free.

    so_string lowered = strings_to_lower(a, so_str("Hello, World!"));
    fmt_printf("'Hello, World!' lowered = '%s'\n", fmt_str(lowered));
    mem_delete_string(a, lowered);
}
