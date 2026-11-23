// An error is a sentinel value that wraps a string literal.
// Errors are compared by identity, not by value.
// Functions return so_error* (NULL means success).
#include <stdio.h>

#include "so/builtin/builtin.h"

// Create a new error with the given message.
static so_error err_oops = errors_new("something went wrong");

static so_error* read_data(bool fail) {
    if (fail) {
        // Simulate an error condition.
        return &err_oops;
    }
    // Success.
    return NULL;
}

int main(void) {
    // Print the error message.
    printf("err_oops = %s\n", err_oops.msg);

    // NULL means there is no error.
    so_error* err = read_data(false);
    if (err == NULL) {
        printf("read_data succeeded\n");
    }

    // Compare errors by identity.
    err = read_data(true);
    if (err == &err_oops) {
        printf("read_data returned err_oops\n");
    } else {
        printf("read_data returned a different error\n");
    }
}
