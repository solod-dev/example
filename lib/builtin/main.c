// The builtin package provides core library types and functions:
// strings, slices, errors and panic.

#include "so/builtin/builtin.h"
#include "so/fmt/fmt.h"

static void strings(void) {
    // so_string is an immutable sequence of bytes, usually UTF-8.
    // It is not NUL-terminated.
    fmt_printf("--- Strings ---\n");

    // Create a string from a string literal.
    so_string s = so_str("hello world");
    fmt_printf("s = %s\n", fmt_str(s));
    fmt_printf("s.len = %d\n", fmt_int(s.len));

    // Create a string from a C string (a view, not a copy).
    const char* cstr = "hello";
    so_string hello = so_make_string(cstr);
    fmt_println(fmt_str(hello));

    // Copy a string into a NUL-terminated C string buffer.
    char buf[16];
    if (so_string_cstr(hello, buf, so_countof(buf))) {
        fmt_printf("cstr = %s\n", fmt_cstr(buf));
    }

    // Take a substring (a view, not a copy).
    so_string world = so_string_slice(s, 6, 11);
    fmt_printf("s[6:11] = %s\n", fmt_str(world));

    // Compare strings.
    bool are_equal = so_string_eq(world, so_str("world"));
    fmt_printf("s[6:11] == world? %t\n", fmt_bool(are_equal));

    // Get a byte by index.
    so_byte ch = so_at(s, 4);
    fmt_printf("s[4] = %c\n", fmt_uint(ch));
}

static void slices(void) {
    // The only predefined slice types are:
    // - so_bytes - a slice of so_byte (uint8_t).
    // - so_strings - a slice of so_string.
    //
    // You can define new slices for other types like this:
    // so_define_slice(i32s, int32_t);
    fmt_printf("--- Slices ---\n");

    // A slice viewing an array: len = cap = 5.
    so_byte arr[] = {1, 2, 3, 4, 5};
    so_bytes s = so_make_slice(so_bytes, arr);
    fmt_printf("s = [%d %d ...]\n", fmt_int(so_at(s, 0)), fmt_int(so_at(s, 1)));
    fmt_printf("s.len = %d\n", fmt_int(s.len));

    // Get and set elements by index.
    so_at(s, 0) = 10;
    fmt_printf("s[0] = %d\n", fmt_int(so_at(s, 0)));

    // Reslice: a view of s[1:3] that shares the same array.
    so_bytes mid = so_slice(s, 1, 3);
    fmt_printf("mid = s[1:3] = [%d %d]\n", fmt_int(so_at(mid, 0)), fmt_int(so_at(mid, 1)));
    fmt_printf("mid.len=%d mid.cap=%d\n", fmt_int(mid.len), fmt_int(mid.cap));

    // Append some elements to a slice. Built-ins never allocate,
    // so you can only append within the existing slice capacity.
    so_bytes empty = so_slice(s, 0, 0);
    so_bytes abc = so_append(empty, 'a', 'b', 'c');
    fmt_printf("[] + a + b + c = %s\n", fmt_str(so_bytes_string(abc)));

    // Append a whole string (or slice). Like so_append, so_extend
    // never allocates and panics if the slice is out of capacity.
    so_bytes abcde = so_extend(abc, so_str("de"));
    fmt_printf("[a b c] + [d e] = %s\n", fmt_str(so_bytes_string(abcde)));
    // The slice is full, so appending more would panic.
    // abcde = so_append(abcde, 'f');

    // Copy a string (or slice) into a slice. so_copy copies only as
    // many elements as fit and returns the count.
    so_byte dst[2];
    so_int n = so_copy(so_make_slice(so_bytes, dst), so_str("xyz"));
    fmt_printf("copy [x y z]: n=%d dst[1]=%c\n", fmt_int(n), fmt_uint(dst[1]));
}

// A package-level error, compared by identity.
static so_error err_negative = errors_new("negative number");

// half returns n/2 or an error if n is negative.
static so_error* half(so_int n, so_int* out) {
    if (n < 0) {
        return &err_negative;
    }
    *out = n / 2;
    return NULL;
}

static void errors(void) {
    fmt_printf("--- Errors ---\n");

    // NULL means success.
    so_int n = 0;
    so_error* err = half(10, &n);
    fmt_printf("err = %v\n", fmt_err(err));
    fmt_printf("n = %d\n", fmt_int(n));

    // Errors are compared by pointer.
    err = half(-1, &n);
    fmt_printf("err = %v\n", fmt_err(err));
    fmt_printf("err is err_negative: %t\n", fmt_bool(err == &err_negative));

    // Panic terminates the program immediately; there is no recovery.
    // so_panic("busted!");
}

int main(void) {
    strings();
    slices();
    errors();
}
