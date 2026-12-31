// The flag package provides command-line flag parsing.

#include "so/flag/flag.h"
#include "so/fmt/fmt.h"
#include "so/mem/mem.h"
#include "so/os/os.h"

int main(int argc, char** argv) {
    // Convert main's argc/argv into a slice of strings (starting with the program name).
    so_strings args = os_args(&mem_system, argc, argv);

    // Create a flag set named after the program.
    flag_set fs = flag_new_set(so_at(args, 0));

    // Basic flag declarations are available for string, integer, float, and boolean options.
    // Each flag_set_* function takes a pointer to the variable that will hold the parsed value.
    so_string word = {0};
    flag_set_string(&fs, &word, so_str("word"), so_str("foo"), so_str("a string"));

    so_int num = 0;
    flag_set_int(&fs, &num, so_str("num"), 42, so_str("an int"));

    bool ok = false;
    flag_set_bool(&fs, &ok, so_str("ok"), false, so_str("a bool"));

    // Parse all arguments after the program name.
    so_error* err = flag_set_parse(&fs, so_slice(args, 1, args.len));
    if (err == &flag_err_help) {
        mem_delete_slice(&mem_system, args);
        return 0;
    }
    if (err != NULL) {
        mem_delete_slice(&mem_system, args);
        return 2;
    }

    // Print the parsed flag values and any trailing positional arguments.
    fmt_printf("word = %s\n", fmt_str(word));
    fmt_printf("num = %d\n", fmt_int(num));
    fmt_printf("ok = %t\n", fmt_bool(ok));

    so_strings tail = flag_set_args(&fs);
    for (so_int i = 0; i < tail.len; i++) {
        fmt_printf("tail[%d] = %s\n", fmt_int(i), fmt_str(so_at(tail, i)));
    }

    // The raw command-line arguments are available in args.
    fmt_printf("os_args:\n");
    for (so_int i = 0; i < args.len; i++) {
        fmt_printf("%d: %s\n", fmt_int(i), fmt_str(so_at(args, i)));
    }

    mem_delete_slice(&mem_system, args);
}
