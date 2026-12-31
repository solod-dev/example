// head - display first lines of a file.
//
// make build example=apps/head
// ./build/head -n 5 data/rains.txt

#include "so/bufio/bufio.h"
#include "so/flag/flag.h"
#include "so/fmt/fmt.h"
#include "so/io/io.h"
#include "so/mem/mem.h"
#include "so/os/os.h"

// head_lines writes the first count lines from r to standard output.
static void head_lines(io_reader r, so_int count) {
    bufio_scanner scanner = bufio_new_scanner(&mem_system, r);
    for (so_int printed = 0; printed < count && bufio_scanner_scan(&scanner); printed++) {
        fmt_println(fmt_str(bufio_scanner_text(&scanner)));
    }
    bufio_scanner_free(&scanner);
}

// head_bytes writes the first count bytes from r to standard output.
static void head_bytes(io_reader r, so_int count) {
    os_file sout = os_stdout();
    io_limited_reader lr = io_limit_reader(r, count);
    io_copy(os_file_as_writer(&sout), io_limited_reader_as_reader(&lr), NULL);
}

// head writes the first n_lines lines or n_bytes bytes from r to standard output.
static void head(io_reader r, so_int n_lines, so_int n_bytes) {
    if (n_bytes > 0) {
        head_bytes(r, n_bytes);
    } else {
        head_lines(r, n_lines);
    }
}

int main(int argc, char** argv) {
    int exit_code = 0;
    so_strings args = os_args(&mem_system, argc, argv);

    flag_set fs = flag_new_set(so_at(args, 0));
    so_int n_lines = 10;
    so_int n_bytes = 0;
    flag_set_int(&fs, &n_lines, so_str("n"), 10, so_str("print count lines of each of the specified files"));
    flag_set_int(&fs, &n_bytes, so_str("c"), 0, so_str("print bytes of each of the specified files"));

    so_error* err = flag_set_parse(&fs, so_slice(args, 1, args.len));
    if (err == &flag_err_help) goto cleanup;
    if (err != NULL) {
        exit_code = 2;
        goto cleanup;
    }

    so_strings files = flag_set_args(&fs);
    if (files.len == 0) {
        os_file sin = os_stdin();
        head(os_file_as_reader(&sin), n_lines, n_bytes);
        goto cleanup;
    }

    os_file serr = os_stderr();
    for (so_int i = 0; i < files.len; i++) {
        so_string fname = so_at(files, i);
        if (files.len > 1) {
            if (i > 0) fmt_println(fmt_cstr(""));
            fmt_printf("==> %s <==\n", fmt_str(fname));
        }

        os_file f = {0};
        err = os_open(fname, &f);
        if (err != NULL) {
            fmt_fprintf(os_file_as_writer(&serr), "head: %s: %v\n", fmt_str(fname), fmt_err(err));
            exit_code = 1;
            continue;
        }
        head(os_file_as_reader(&f), n_lines, n_bytes);
        os_file_close(&f);
    }

cleanup:
    mem_delete_slice(&mem_system, args);
    return exit_code;
}
