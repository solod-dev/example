// The strconv package provides functions for converting
// between strings and basic data types.

#include "so/fmt/fmt.h"
#include "so/strconv/strconv.h"

int main(void) {
    // Parse a float. "64" tells how many bits of precision to parse.
    double f = 0;
    strconv_parse_float(so_str("1.234"), 64, &f);
    fmt_println(fmt_float(f));

    // Parse an integer. "0" means infer the base from the string,
    // and "64" requires that the result fit in 64 bits.
    int64_t i = 0;
    strconv_parse_int(so_str("123"), 0, 64, &i);
    fmt_println(fmt_int(i));

    // Integer parsing recognizes hex-formatted numbers.
    int64_t d = 0;
    strconv_parse_int(so_str("0x1c8"), 0, 64, &d);
    fmt_println(fmt_int(d));

    // Parse an unsigned integer.
    uint64_t u = 0;
    strconv_parse_uint(so_str("789"), 0, 64, &u);
    fmt_println(fmt_uint(u));

    // Atoi is a convenience function for basic base-10 int parsing.
    so_int k = 0;
    strconv_atoi(so_str("135"), &k);  // same as strconv_parse_int(..., 10, 0, ...)
    fmt_println(fmt_int(k));

    // Parse functions return an error on bad input.
    so_error* err = strconv_atoi(so_str("wat"), &k);
    fmt_println(fmt_err(err));
}
