// uniq - filter out repeated lines in a sorted file.
//
// make build example=apps/uniq
// sort data/fruits.txt | ./build/uniq

#include "so/bufio/bufio.h"
#include "so/flag/flag.h"
#include "so/fmt/fmt.h"
#include "so/io/io.h"
#include "so/mem/mem.h"
#include "so/os/os.h"
#include "so/strings/strings.h"

// print_line prints a line with an optional count prefix.
static void print_line(so_string line, so_int count, bool show_count) {
    if (show_count) {
        fmt_printf("%4d %s\n", fmt_int(count), fmt_str(line));
    } else {
        fmt_println(fmt_str(line));
    }
}

// uniq writes the unique adjacent lines from r to standard output, optionally with counts.
static void uniq(io_reader r, bool show_count) {
    bufio_scanner scanner = bufio_new_scanner(&mem_system, r);

    // Clone the previous line because bufio_scanner_text returns a view
    // that may be overwritten by the next scan.
    so_string prev = {0};
    bool has_prev = false;
    so_int count = 0;

    while (bufio_scanner_scan(&scanner)) {
        so_string line = bufio_scanner_text(&scanner);
        if (!has_prev) {
            prev = strings_clone(&mem_system, line);
            has_prev = true;
            count = 1;
            continue;
        }
        if (so_string_eq(line, prev)) {
            count++;
        } else {
            print_line(prev, count, show_count);
            mem_delete_string(&mem_system, prev);
            prev = strings_clone(&mem_system, line);
            count = 1;
        }
    }

    if (has_prev) {
        print_line(prev, count, show_count);
        mem_delete_string(&mem_system, prev);
    }
    bufio_scanner_free(&scanner);
}

int main(int argc, char** argv) {
    int exit_code = 0;
    so_strings args = os_args(&mem_system, argc, argv);

    flag_set fs = flag_new_set(so_at(args, 0));
    bool show_count = false;
    flag_set_bool(&fs, &show_count, so_str("c"), false, so_str("count occurrences of each line"));

    so_error* err = flag_set_parse(&fs, so_slice(args, 1, args.len));
    if (err == &flag_err_help) goto cleanup;
    if (err != NULL) {
        exit_code = 2;
        goto cleanup;
    }

    so_strings files = flag_set_args(&fs);
    if (files.len == 0 || so_string_eq(so_at(files, 0), so_str("-"))) {
        os_file sin = os_stdin();
        uniq(os_file_as_reader(&sin), show_count);
        goto cleanup;
    }

    so_string fname = so_at(files, 0);
    os_file f = {0};
    err = os_open(fname, &f);
    if (err != NULL) {
        os_file serr = os_stderr();
        fmt_fprintf(os_file_as_writer(&serr), "uniq: %s: %v\n", fmt_str(fname), fmt_err(err));
        exit_code = 1;
        goto cleanup;
    }

    uniq(os_file_as_reader(&f), show_count);
    os_file_close(&f);

cleanup:
    mem_delete_slice(&mem_system, args);
    return exit_code;
}
