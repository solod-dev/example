// The os package provides basic functions
// for working with the file system.

#include "so/fmt/fmt.h"
#include "so/os/os.h"

int main(void) {
    // Create a new sub-directory in the current working directory.
    so_error* err = os_mkdir(so_str("subdir"), 0755);
    if (err != NULL) so_panic(err->msg);

    // Create a couple of empty files.
    err = os_write_file(so_str("subdir/a.txt"), (so_bytes){0}, 0644);
    if (err != NULL) goto cleanup;
    err = os_write_file(so_str("subdir/b.txt"), (so_bytes){0}, 0644);
    if (err != NULL) goto cleanup;

    // Iterate over directory contents.
    os_dir d = {0};
    os_dir_entry entry = {0};
    err = os_open_dir(so_str("subdir"), &d);
    if (err != NULL) goto cleanup;

    while (os_dir_next(&d, &entry)) {
        fmt_println(entry.name);
    }
    os_dir_close(&d);
    err = os_dir_err(&d);

cleanup:
    // Delete the directory and its contents.
    os_remove(so_str("subdir/a.txt"));
    os_remove(so_str("subdir/b.txt"));
    os_remove(so_str("subdir"));
    if (err != NULL) so_panic(err->msg);
}
