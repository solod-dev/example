// cat - concatenate and print files.
//
// make build example=apps/cat
// ./build/cat data/hello.txt

#include "so/fmt/fmt.h"
#include "so/io/io.h"
#include "so/mem/mem.h"
#include "so/os/os.h"

// cat writes all data from f to standard output.
so_error* cat(os_file f) {
    os_file sout = os_stdout();
    return io_copy(os_file_as_writer(&sout), os_file_as_reader(&f), NULL);
}

// write_err writes an error message to standard error.
void write_err(so_string name, so_error* err) {
    os_file serr = os_stderr();
    fmt_fprintf(os_file_as_writer(&serr),
                "cat: %s: %v\n", fmt_str(name), fmt_err(err));
}

int main(int argc, char** argv) {
    int exit_code = 0;
    so_strings args = os_args(&mem_system, argc, argv);

    if (args.len == 1) {  // only the program name
        so_error* err = cat(os_stdin());
        if (err != NULL) {
            write_err(so_str("-"), err);
            exit_code = 1;
        }
        goto cleanup;
    }

    for (so_int i = 1; i < args.len; i++) {
        so_string fname = so_at(args, i);

        // "-" means reading from stdin.
        if (so_string_eq(fname, so_str("-"))) {
            so_error* err = cat(os_stdin());
            if (err != NULL) {
                write_err(so_str("-"), err);
                exit_code = 1;
            }
            continue;
        }

        // Otherwise, read from a file.
        os_file f = {0};
        so_error* err = os_open(fname, &f);
        if (err != NULL) {
            write_err(fname, err);
            exit_code = 1;
            continue;
        }

        err = cat(f);
        if (err != NULL) {
            write_err(fname, err);
            exit_code = 1;
        }
        os_file_close(&f);
    }

cleanup:
    mem_delete_slice(&mem_system, args);
    return exit_code;
}
