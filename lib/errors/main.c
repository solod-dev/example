// An error is a sentinel value that wraps a string literal.
// Errors are compared by identity, not by value.
#include <stdio.h>

#include "so/builtin/builtin.h"

// Create a new error with the given message.
// Only create errors at the file level.
static so_error err_oops = errors_new("something went wrong");

// Functions return so_error* if they can fail.
static so_error* read_data(bool fail) {
    if (fail) {
        // Simulate an error condition.
        return &err_oops;
    }

    // Don't use errors_new inside a function, otherwise you'd
    // be returning a pointer to a stack-allocated object.
    // so_error err = errors_new("another error");

    // Success.
    return NULL;
}

int main(void) {
    // Print the error message.
    printf("err_oops = %s\n", err_oops.msg);

    // NULL means there is no error.
    so_error* err = read_data(false);
    if (err == NULL) {
        printf("success\n");
    }

    // Compare errors by identity.
    err = read_data(true);
    if (err == &err_oops) {
        printf("err_oops\n");
    } else {
        printf("other error\n");
    }
}
