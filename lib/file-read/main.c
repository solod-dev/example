// The os package, together with bufio, provides
// a convenient API for reading files.

#include "so/bufio/bufio.h"
#include "so/fmt/fmt.h"
#include "so/io/io.h"
#include "so/mem/mem.h"
#include "so/os/os.h"

// Panic on error, to make examples more concise.
// Don't do this in production code.
static void check(so_error* err) {
    if (err != NULL) so_panic(err->msg);
}

static void read_full(so_string fpath) {
    // One of the simplest ways to read a file is to load
    // its entire contents into memory with os_read_file.
    so_bytes data = {0};
    so_error* err = os_read_file(&mem_system, fpath, &data);
    check(err);

    fmt_println(fmt_str(fpath));
    os_file out = os_stdout();
    err = os_file_write(&out, data, NULL);
    check(err);

    mem_delete_slice(&mem_system, data);
}

static void read_parts(so_string fpath) {
    // You'll often want more control over how and what parts of
    // a file are read. For these tasks, open the file with os_open
    // and use os_file_read and os_file_seek on the returned os_file.
    os_file f = {0};
    so_error* err = os_open(fpath, &f);
    check(err);

    fmt_println(fmt_str(fpath));
    {
        // Read some bytes from the beginning of the file.
        // Allow up to 7 to be read, and note how many were actually read.
        so_byte buf[7];
        so_bytes data = so_make_slice(so_bytes, buf);

        so_int n1 = 0;
        err = os_file_read(&f, data, &n1);
        check(err);

        so_string s = so_bytes_string(so_slice(data, 0, n1));
        fmt_printf("%d bytes: %s\n", fmt_int(n1), fmt_str(s));
    }

    {
        // You can also seek to a known location in the file
        // and read from there.
        int64_t offset = 0;
        err = os_file_seek(&f, 8, io_seek_start, &offset);
        check(err);

        so_byte buf[3];
        so_bytes data = so_make_slice(so_bytes, buf);
        so_int n2 = 0;
        err = os_file_read(&f, data, &n2);
        check(err);

        so_string s = so_bytes_string(so_slice(data, 0, n2));
        fmt_printf("%d bytes @ %d: %s\n", fmt_int(n2), fmt_int(offset), fmt_str(s));
    }

    {
        // Other methods of seeking are relative to the
        // current cursor position.
        err = os_file_seek(&f, 2, io_seek_current, NULL);
        check(err);

        // And relative to the end of the file.
        os_file_seek(&f, -4, io_seek_end, NULL);
        check(err);

        // To rewind, seek to a zero offset from the start of the file.
        os_file_seek(&f, 0, io_seek_start, NULL);
        check(err);
    }

    {
        // The bufio package provides a buffered reader,
        // which makes small reads more efficient.
        bufio_reader r = bufio_new_reader(&mem_system, os_file_as_reader(&f));
        so_bytes data = {0};
        err = bufio_reader_peek(&r, 7, &data);
        check(err);
        fmt_printf("7 bytes: %s\n", fmt_str(so_bytes_string(data)));
        bufio_reader_free(&r);
    }

    // Close the file when done.
    err = os_file_close(&f);
    check(err);
}

int main(void) {
    so_string fpath = so_str("./data/rains.txt");
    read_full(fpath);
    fmt_printf("---\n");
    read_parts(fpath);
}
