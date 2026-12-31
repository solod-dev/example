// reverse - read a file and print each line reversed (byte-wise).
//
// make build example=apps/reverse
// ./build/reverse data/fruits.txt

#include "so/bufio/bufio.h"
#include "so/fmt/fmt.h"
#include "so/mem/mem.h"
#include "so/os/os.h"

// reverse reverses the bytes of b in place.
static void reverse(so_bytes b) {
    so_int i = 0;
    so_int j = b.len - 1;
    while (i < j) {
        so_byte tmp = so_at(b, i);
        so_at(b, i) = so_at(b, j);
        so_at(b, j) = tmp;
        i++;
        j--;
    }
}

int main(int argc, char** argv) {
    int exit_code = 0;
    so_strings args = os_args(&mem_system, argc, argv);

    if (args.len < 2) {
        os_file serr = os_stderr();
        fmt_fprintf(os_file_as_writer(&serr), "Usage: reverse <file>\n");
        exit_code = 1;
        goto cleanup;
    }

    so_string fname = so_at(args, 1);
    os_file f = {0};
    so_error* err = os_open(fname, &f);
    if (err != NULL) {
        os_file serr = os_stderr();
        fmt_fprintf(os_file_as_writer(&serr), "reverse: %s: %v\n", fmt_str(fname), fmt_err(err));
        exit_code = 1;
        goto cleanup;
    }

    bufio_scanner scanner = bufio_new_scanner(&mem_system, os_file_as_reader(&f));
    while (bufio_scanner_scan(&scanner)) {
        so_bytes b = bufio_scanner_bytes(&scanner);
        reverse(b);
        fmt_println(fmt_str(so_bytes_string(b)));
    }
    bufio_scanner_free(&scanner);
    os_file_close(&f);

cleanup:
    mem_delete_slice(&mem_system, args);
    return exit_code;
}
