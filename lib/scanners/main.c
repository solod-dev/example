// A line filter is a common type of program that reads input on stdin,
// processes it, and then prints some derived result to stdout.
// grep and sed are common line filters.
//
// Here's an example line filter that writes
// a capitalized version of all input text.
//
// echo 'hello world' | make run example=lib/scanners

#include "so/bufio/bufio.h"
#include "so/fmt/fmt.h"
#include "so/mem/mem.h"
#include "so/os/os.h"
#include "so/strings/strings.h"

int main(void) {
    // Wrapping the unbuffered os_stdin with a buffered scanner gives
    // a scan function that advances the scanner to the next token
    // (the next line by default).
    os_file in = os_stdin();
    bufio_scanner scanner = bufio_new_scanner(&mem_system, os_file_as_reader(&in));

    while (bufio_scanner_scan(&scanner)) {
        // bufio_scanner_text returns the current token (here the next line),
        // as a view valid until the next scan.
        so_string line = bufio_scanner_text(&scanner);
        so_string upper = strings_to_upper(&mem_system, line);
        fmt_println(fmt_str(upper));
        mem_delete_string(&mem_system, upper);
    }

    // Check for errors during scan. End of file
    // is expected and not reported as an error.
    so_error* err = bufio_scanner_err(&scanner);
    bufio_scanner_free(&scanner);
    if (err != NULL) {
        os_file err_out = os_stderr();
        fmt_fprintf(os_file_as_writer(&err_out), "error: %v\n", fmt_err(err));
        os_exit(1);
    }
}
