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
    mem_allocator a = mem_stack_allocator(4096);
    so_strings args = os_args(&a, argc, argv);

    if (args.len < 2) {
        fmt_fprintf(os_stderr_writer, "Usage: reverse <file>\n");
        return 2;
    }

    so_string fname = so_at(args, 1);
    os_file f = {0};
    so_error* err = os_open(fname, &f);
    if (err != NULL) {
        fmt_fprintf(os_stderr_writer, "reverse: %s: %v\n", fname, err);
        return 1;
    }

    bufio_scanner scanner = bufio_new_scanner(&mem_system, os_file_as_reader(&f));
    while (bufio_scanner_scan(&scanner)) {
        so_bytes b = bufio_scanner_bytes(&scanner);
        reverse(b);
        fmt_println(b);
    }
    bufio_scanner_free(&scanner);
    os_file_close(&f);
}
