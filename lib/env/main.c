// The os package provides basic functions
// for accessing environment variables.

#include "so/builtin/builtin.h"
#include "so/fmt/fmt.h"
#include "so/os/os.h"

int main(void) {
    so_byte abuf[64];
    so_bytes buf = so_make_slice(so_bytes, abuf);

    // Set a key/value pair.
    so_string tok_name = so_str("TOKEN");
    so_error* err = os_setenv(tok_name, so_str("42"));
    if (err != NULL) so_panic(err->msg);

    // Get a value for a key.
    so_string tok_val = os_getenv(buf, tok_name);
    fmt_printf("token = %s\n", fmt_str(tok_val));

    // os_getenv returns an empty string if the key
    // is not present in the environment.
    so_string sec_name = so_str("SECRET");
    so_string sec_val = os_getenv(buf, sec_name);
    fmt_printf("secret = %s\n", fmt_str(sec_val));

    // Unset a key.
    err = os_unsetenv(tok_name);
    if (err != NULL) so_panic(err->msg);
    tok_val = os_getenv(buf, tok_name);
    fmt_printf("token = %s\n", fmt_str(tok_val));
}
