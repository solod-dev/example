// The os package provides basic functions
// for accessing environment variables.

#include "so/fmt/fmt.h"
#include "so/os/os.h"

int main(void) {
    so_bytes buf = so_make_bytes(64);

    // Set a key/value pair.
    so_string tok_name = so_str("TOKEN");
    so_error* err = os_setenv(tok_name, so_str("42"));
    if (err != NULL) so_panic(err->msg);

    // Get a value for a key.
    so_string tok_val = os_getenv(buf, tok_name);
    fmt_printf("token = %s\n", tok_val);

    // os_getenv returns an empty string if the key
    // is not present in the environment.
    so_string sec_name = so_str("SECRET");
    so_string sec_val = os_getenv(buf, sec_name);
    fmt_printf("secret = %s\n", sec_val);

    // Unset a key.
    err = os_unsetenv(tok_name);
    if (err != NULL) so_panic(err->msg);
    tok_val = os_getenv(buf, tok_name);
    fmt_printf("token = %s\n", tok_val);
}
