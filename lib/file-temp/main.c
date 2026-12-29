// The os package provides basic functions
// for working with temporary files and directories.

#include "so/fmt/fmt.h"
#include "so/os/os.h"

static void check(so_error* err) {
    if (err != NULL) so_panic(err->msg);
}

int main(void) {
    so_byte abuf[os_max_path_len];
    so_bytes buf = so_make_slice(so_bytes, abuf);

    // The easiest way to create a temporary file is by using os_create_temp.
    // It creates the file and opens it for reading and writing. Passing an
    // empty string for dir creates the file in the default OS temp directory.
    os_file f = {0};
    so_string fname = {0};
    so_error* err = os_create_temp(buf, so_str(""), so_str("tfile_"), &f, &fname);
    check(err);

    // The temp file name starts with the given pattern prefix
    // and the rest is chosen automatically.
    fmt_printf("path = %v\n", fmt_str(fname));

    // Write some data to the file, then close and remove it when done.
    so_byte data[] = {1, 2, 3, 4};
    err = os_file_write(&f, so_make_slice(so_bytes, data), NULL);
    check(err);
    err = os_file_close(&f);
    check(err);
    err = os_remove(fname);
    check(err);

    // To create a temporary directory, use os_mkdir_temp. It takes the same
    // dir and pattern arguments as os_create_temp, and stores the new path
    // instead of opening a file.
    so_string dname = {0};
    err = os_mkdir_temp(buf, so_str(""), so_str("tdir_"), &dname);
    check(err);
    fmt_printf("dir = %s\n", fmt_str(dname));

    // Delete the directory when done.
    err = os_remove(dname);
    check(err);
}
