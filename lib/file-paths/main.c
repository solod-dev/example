// The filepath package provides functions to parse and construct
// file paths in a way that is portable between operating systems.

#include "so/filepath/filepath.h"
#include "so/fmt/fmt.h"
#include "so/mem/mem.h"
#include "so/strings/strings.h"

int main(void) {
    // Сonstruct a hierarchical path from a slice of elements.
    so_string p1[] = {so_str("dir1"), so_str("dir2"), so_str("filename")};
    so_string p = filepath_join(&mem_system, so_make_slice(so_strings, p1));
    fmt_printf("p = %v\n", fmt_str(p));

    // Join also normalizes paths by removing extra separators and directory changes.
    so_string p2[] = {so_str("dir1//"), so_str("filename")};
    so_string q = filepath_join(&mem_system, so_make_slice(so_strings, p2));
    fmt_println(fmt_str(q));
    mem_delete_string(&mem_system, q);

    so_string p3[] = {so_str("dir1/../dir1"), so_str("filename")};
    q = filepath_join(&mem_system, so_make_slice(so_strings, p3));
    fmt_println(fmt_str(q));
    mem_delete_string(&mem_system, q);

    // Split a path into the directory and the file.
    // filepath_dir writes into a caller-provided buffer (at least p.len + 2 bytes).
    so_byte abuf[64];
    so_bytes buf = so_make_slice(so_bytes, abuf);
    fmt_printf("dir(p) = %v\n", fmt_str(filepath_dir(buf, p)));
    fmt_printf("base(p) = %v\n", fmt_str(filepath_base(p)));
    mem_delete_string(&mem_system, p);

    // Check whether a path is absolute.
    bool is_abs = filepath_is_abs(so_str("dir/file"));
    fmt_printf("dir/file is abs? %t\n", fmt_bool(is_abs));
    is_abs = filepath_is_abs(so_str("/dir/file"));
    fmt_printf("/dir/file is abs? %t\n", fmt_bool(is_abs));

    // Get the file extension.
    so_string filename = so_str("config.json");
    so_string ext = filepath_ext(filename);
    // Get the file's name with the extension removed.
    so_string stem = strings_trim_suffix(filename, ext);
    fmt_println(fmt_str(stem), fmt_str(ext));

    // Find a relative path between a base and a target.
    // Returns an error if the target cannot be made relative to base.
    so_string rel = {0};
    so_error* err = filepath_rel(&mem_system, so_str("a/b"), so_str("a/b/t/file"), &rel);
    if (err != NULL) so_panic(err->msg);
    fmt_printf("a/b/t/file relative to a/b = %v\n", fmt_str(rel));
    mem_delete_string(&mem_system, rel);

    err = filepath_rel(&mem_system, so_str("a/b"), so_str("a/c/t/file"), &rel);
    if (err != NULL) so_panic(err->msg);
    fmt_printf("a/c/t/file relative to a/b = %v\n", fmt_str(rel));
    mem_delete_string(&mem_system, rel);
}
