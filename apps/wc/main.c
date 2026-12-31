// wc - word, line, character, and byte count (reads from standard input).
//
// make build example=apps/wc
// cat data/rains.txt | ./build/wc -w

#include "so/flag/flag.h"
#include "so/fmt/fmt.h"
#include "so/io/io.h"
#include "so/mem/mem.h"
#include "so/os/os.h"

typedef struct {
    bool lines;
    bool words;
    bool bytes;
    bool chars;
} wc_opts;

typedef struct {
    so_int lines;
    so_int words;
    so_int bytes;
    so_int chars;
} wc_counts;

// wc counts the lines, words, bytes, and characters in r.
static so_error* wc(io_reader r, wc_opts opts, wc_counts* out) {
    wc_counts c = {0};
    so_byte abuf[4096];
    so_bytes buf = so_make_slice(so_bytes, abuf);
    bool in_word = false;

    for (;;) {
        so_int n = 0;
        so_error* err = io_reader_read(r, buf, &n);
        c.bytes += n;
        for (so_int i = 0; i < n; i++) {
            so_byte b = abuf[i];
            if (b == '\n') {
                c.lines++;
            }
            if (b == ' ' || b == '\t' || b == '\n' || b == '\r' || b == '\f' || b == '\v') {
                in_word = false;
            } else if (!in_word) {
                in_word = true;
                c.words++;
            }
            if (opts.chars && (b & 0xC0) != 0x80) {  // start of UTF-8 character
                c.chars++;
            }
        }
        if (err == &io_eof) {
            *out = c;
            return NULL;
        }
        if (err != NULL) {
            return err;
        }
    }
}

// print_counts prints the selected counts in c.
static void print_counts(wc_counts c, wc_opts opts) {
    if (opts.lines) fmt_printf("%8d", fmt_int(c.lines));
    if (opts.words) fmt_printf("%8d", fmt_int(c.words));
    if (opts.bytes) fmt_printf("%8d", fmt_int(c.bytes));
    if (opts.chars) fmt_printf("%8d", fmt_int(c.chars));
    fmt_printf("\n");
}

int main(int argc, char** argv) {
    int exit_code = 0;
    so_strings args = os_args(&mem_system, argc, argv);

    flag_set fs = flag_new_set(so_at(args, 0));
    wc_opts opts = {0};
    flag_set_bool(&fs, &opts.lines, so_str("l"), false, so_str("count lines"));
    flag_set_bool(&fs, &opts.words, so_str("w"), false, so_str("count words"));
    flag_set_bool(&fs, &opts.bytes, so_str("c"), false, so_str("count bytes"));
    flag_set_bool(&fs, &opts.chars, so_str("m"), false, so_str("count characters"));

    so_error* err = flag_set_parse(&fs, so_slice(args, 1, args.len));
    if (err == &flag_err_help) goto cleanup;
    if (err != NULL) {
        exit_code = 2;
        goto cleanup;
    }

    if (!opts.lines && !opts.words && !opts.bytes && !opts.chars) {
        opts.lines = true;
        opts.words = true;
        opts.bytes = true;
    }

    os_file sin = os_stdin();
    wc_counts c = {0};
    err = wc(os_file_as_reader(&sin), opts, &c);
    if (err != NULL) {
        os_file serr = os_stderr();
        fmt_fprintf(os_file_as_writer(&serr), "wc: %v\n", fmt_err(err));
        exit_code = 1;
    } else {
        print_counts(c, opts);
    }

cleanup:
    mem_delete_slice(&mem_system, args);
    return exit_code;
}
