// The os package, together with bufio, provides
// a convenient API for writing files.

#include "so/bufio/bufio.h"
#include "so/filepath/filepath.h"
#include "so/fmt/fmt.h"
#include "so/mem/mem.h"
#include "so/os/os.h"

static void check(so_error* err) {
    if (err != NULL) so_panic(err->msg);
}

static void write_full(void) {
    so_bytes data = so_string_bytes(so_str("hello\nsolod\n"));

    // Build a path using a temp directory and
    // OS-specific separators (e.g. /tmp/dat1).
    so_byte tbuf[os_max_path_len];
    so_string parts[] = {os_temp_dir(so_make_slice(so_bytes, tbuf)), so_str("dat1")};
    so_string fpath = filepath_join(&mem_system, so_make_slice(so_strings, parts));

    // Dump data into a file.
    so_error* err = os_write_file(fpath, data, 0644);
    if (err != NULL) so_panic(err->msg);
    mem_delete_string(&mem_system, fpath);
}

static void write_parts(void) {
    // Build a path (e.g. /tmp/dat2).
    so_byte tbuf[os_max_path_len];
    so_string parts[] = {os_temp_dir(so_make_slice(so_bytes, tbuf)), so_str("dat2")};
    so_string fpath = filepath_join(&mem_system, so_make_slice(so_strings, parts));

    // For more granular writes, open a file for writing.
    os_file f = {0};
    so_error* err = os_create(fpath, &f);
    check(err);
    mem_delete_string(&mem_system, fpath);

    // Write some bytes to the file.
    so_byte raw[] = {115, 111, 109, 101, 10};  // "some\n"
    so_int n = 0;
    err = os_file_write(&f, so_make_slice(so_bytes, raw), &n);
    check(err);
    fmt_printf("wrote %d bytes\n", fmt_int(n));

    // Write a string to the file.
    err = os_file_write_string(&f, so_str("writes\n"), &n);
    check(err);
    fmt_printf("wrote %d bytes\n", fmt_int(n));

    // Flush writes to stable storage.
    err = os_file_sync(&f);
    check(err);

    // Use a buffered writer.
    bufio_writer w = bufio_new_writer(&mem_system, os_file_as_writer(&f));
    err = bufio_writer_write_string(&w, so_str("buffered\n"), &n);
    check(err);
    fmt_printf("wrote %d bytes\n", fmt_int(n));

    // Use bufio_writer_flush to ensure all buffered operations
    // have been applied to the underlying writer.
    err = bufio_writer_flush(&w);
    check(err);

    bufio_writer_free(&w);
    err = os_file_close(&f);
    check(err);
}

int main(void) {
    write_full();
    write_parts();
}
