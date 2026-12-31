// wordfreq - count the frequency of each word in a text file
// and print the top N most common words.
// make run example=apps/wordfreq args="-top=3 data/fruits.txt"

#include "so/bufio/bufio.h"
#include "so/cmp/cmp.h"
#include "so/flag/flag.h"
#include "so/fmt/fmt.h"
#include "so/io/io.h"
#include "so/maps/maps.h"
#include "so/mem/mem.h"
#include "so/os/os.h"
#include "so/slices/slices.h"
#include "so/strings/strings.h"

// word_count holds a word and its frequency count.
typedef struct {
    so_string word;
    so_int count;
} word_count;

so_define_slice(word_counts, word_count);
maps_define(word_map, so_string, so_int);

// compare_by_count orders entries by count descending, then alphabetically.
static int compare_by_count(const void* a, const void* b) {
    const word_count* wa = (const word_count*)a;
    const word_count* wb = (const word_count*)b;
    if (wa->count != wb->count) {
        return cmp_compare(wb->count, wa->count);
    }
    return cmp_compare(wa->word, wb->word);
}

// count_words reads words from r, counts their frequencies,
// and returns a slice of word-count pairs sorted by count descending.
static word_counts count_words(io_reader r) {
    bufio_scanner scanner = bufio_new_scanner(&mem_system, r);
    bufio_scanner_split(&scanner, bufio_scan_words);

    // Count the frequency of each word using a map.
    word_map counts = maps_new(word_map, &mem_system, 8);
    while (bufio_scanner_scan(&scanner)) {
        so_string word = bufio_scanner_text(&scanner);
        so_int n = 0;
        if (maps_lookup(&counts, word, &n)) {
            maps_set(&counts, word, n + 1);
        } else {
            // Clone the word so it outlives the scanner's buffer.
            maps_set(&counts, strings_clone(&mem_system, word), 1);
        }
    }
    bufio_scanner_free(&scanner);

    // Collect word-count pairs into a slice and sort by count descending.
    word_counts entries = {0};
    if (maps_len(&counts) > 0) {
        entries = mem_make_slice(&mem_system, word_counts, 0, maps_len(&counts));
        maps_iter it = maps_range(&counts);
        while (maps_iter_next(&it)) {
            word_count entry = {
                .word = maps_iter_key(&counts, &it),
                .count = maps_iter_val(&counts, &it),
            };
            entries = so_append(entries, entry);
        }
        slices_sort_func(entries, compare_by_count);
    }
    maps_free(&counts);

    return entries;
}

// free_entries frees the memory used by the word-count entries.
static void free_entries(word_counts entries) {
    for (so_int i = 0; i < entries.len; i++) {
        mem_delete_string(&mem_system, so_at(entries, i).word);
    }
    mem_delete_slice(&mem_system, entries);
}

int main(int argc, char** argv) {
    int exit_code = 0;
    so_strings args = os_args(&mem_system, argc, argv);

    flag_set fs = flag_new_set(so_at(args, 0));
    so_int top = 10;
    flag_set_int(&fs, &top, so_str("top"), 10, so_str("number of top words to display"));

    so_error* err = flag_set_parse(&fs, so_slice(args, 1, args.len));
    if (err == &flag_err_help) goto cleanup;
    if (err != NULL) {
        exit_code = 2;
        goto cleanup;
    }

    so_strings files = flag_set_args(&fs);
    if (files.len < 1) {
        os_file serr = os_stderr();
        fmt_fprintf(os_file_as_writer(&serr), "Usage: wordfreq [-top N] <file>\n");
        exit_code = 1;
        goto cleanup;
    }

    so_string fname = so_at(files, 0);
    os_file f = {0};
    err = os_open(fname, &f);
    if (err != NULL) {
        os_file serr = os_stderr();
        fmt_fprintf(os_file_as_writer(&serr), "wordfreq: %s: %v\n", fmt_str(fname), fmt_err(err));
        exit_code = 1;
        goto cleanup;
    }

    word_counts entries = count_words(os_file_as_reader(&f));
    os_file_close(&f);

    so_int n = top < entries.len ? top : entries.len;
    for (so_int i = 0; i < n; i++) {
        word_count entry = so_at(entries, i);
        fmt_printf("%d %s\n", fmt_int(entry.count), fmt_str(entry.word));
    }
    free_entries(entries);

cleanup:
    mem_delete_slice(&mem_system, args);
    return exit_code;
}
