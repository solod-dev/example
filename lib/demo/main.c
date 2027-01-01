// A sorted word frequency counter backed by a stack arena.

#include "so/fmt/fmt.h"
#include "so/maps/maps.h"
#include "so/mem/mem.h"
#include "so/slices/slices.h"
#include "so/strings/strings.h"

// Define a map[string]int type.
maps_define(word_counts, so_string, so_int);

int main(void) {
    // Allocate everything from a stack buffer.
    mem_allocator a = mem_stack_allocator(4096);

    // Split text by whitespace (zero-copy) and count word occurrences.
    so_string text = so_str("to be or not to be\n is not a be");
    word_counts counts = maps_new(word_counts, &a, 0);
    strings_iter sit = strings_fields(text);
    so_string word = {0};
    while (strings_iter_next(&sit, &word)) {
        so_int count = maps_get(&counts, word);
        maps_set(&counts, word, count + 1);
    }

    // Collect words into a slice and sort them alphabetically.
    so_strings words = {0};
    maps_iter mit = maps_range(&counts);
    while (maps_iter_next(&mit)) {
        word = maps_iter_key(&counts, &mit);
        words = slices_append(&a, words, word);
    }
    slices_sort(words);  // in-place

    // Print the word counts.
    for (so_int i = 0; i < words.len; i++) {
        word = so_at(words, i);
        so_int count = maps_get(&counts, word);
        fmt_printf("%-4s %d\n", word, count);
    }
}
