// cat - concatenate and print files.
//
// make build example=apps/cat
// ./build/cat data/hello.txt

#include "so/fmt/fmt.h"
#include "so/io/io.h"
#include "so/mem/mem.h"
#include "so/os/os.h"

// write_err writes an error message to standard error.
static void write_err(so_string name, so_error* err) {
    fmt_fprintf(os_stderr_writer, "cat: %s: %v\n", name, err);
}

int main(int argc, char** argv) {
    mem_allocator a = mem_stack_allocator(4096);
    so_strings args = os_args(&a, argc, argv);

    if (args.len == 1) {  // only the program name
        so_error* err = io_copy(os_stdout_writer, os_stdin_reader, NULL);
        if (err != NULL) {
            write_err(so_str("-"), err);
            return 1;
        }
        return 0;
    }

    int exit_code = 0;
    for (so_int i = 1; i < args.len; i++) {
        so_string fname = so_at(args, i);

        // "-" means reading from stdin.
        if (so_string_eq(fname, so_str("-"))) {
            so_error* err = io_copy(os_stdout_writer, os_stdin_reader, NULL);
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

        err = io_copy(os_stdout_writer, os_file_as_reader(&f), NULL);
        if (err != NULL) {
            write_err(fname, err);
            exit_code = 1;
        }
        os_file_close(&f);
    }

    return exit_code;
}
