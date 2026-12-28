// The os package provides basic functions
// for working with the file system.

#include "so/builtin/builtin.h"
#include "so/fmt/fmt.h"
#include "so/os/os.h"

static void remove_all(void) {
    // os_remove deletes a file or an empty directory.
    os_remove(so_str("subdir/a.txt"));
    os_remove(so_str("subdir/b.txt"));
    os_remove(so_str("subdir"));
}

static void check(so_error* err, void (*cleanup)(void)) {
    if (err == NULL) return;
    if (cleanup != NULL) cleanup();
    so_panic(err->msg);
}

int main(void) {
    // Create a new sub-directory in the current working directory.
    so_error* err = os_mkdir(so_str("subdir"), 0755);
    check(err, NULL);

    // Create a couple of empty files.
    err = os_write_file(so_str("subdir/a.txt"), (so_bytes){0}, 0644);
    check(err, remove_all);
    err = os_write_file(so_str("subdir/b.txt"), (so_bytes){0}, 0644);
    check(err, remove_all);

    // Iterate over directory contents.
    os_dir d = {0};
    os_dir_entry entry = {0};
    err = os_open_dir(so_str("subdir"), &d);
    check(err, remove_all);
    while (os_dir_next(&d, &entry)) {
        fmt_println(fmt_str(entry.name));
    }
    os_dir_close(&d);
    check(os_dir_err(&d), remove_all);

    // Delete the directory and its contents.
    remove_all();
}
