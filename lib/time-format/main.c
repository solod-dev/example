// The time package supports formatting and parsing
// using a set of predefined layout constants.

#include "so/fmt/fmt.h"
#include "so/time/time.h"

int main(void) {
    // The format function writes into a caller-provided buffer, so we
    // allocate one large enough for any supported layout and reuse it below.
    so_byte abuf[time_max_format_len];
    so_bytes buf = so_make_slice(so_bytes, abuf);

    // Format a time according to RFC 3339 using the layout constant.
    time_time t = time_now();
    fmt_println(fmt_str(time_time_format(t, buf, time_rfc3339)));

    // Other predefined layouts include RFC 3339 with nanoseconds,
    // date-time, date-only, and time-only.
    fmt_println(fmt_str(time_time_format(t, buf, time_rfc3339_nano)));
    fmt_println(fmt_str(time_time_format(t, buf, time_date_time)));
    fmt_println(fmt_str(time_time_format(t, buf, time_date_only)));
    fmt_println(fmt_str(time_time_format(t, buf, time_time_only)));

    // Format the same instant at a fixed UTC offset (here UTC+03:00).
    time_time t_utc3 = time_time_in(t, 3 * 3600);
    fmt_println(fmt_str(time_time_format(t_utc3, buf, time_rfc3339)));

    // For custom formats you can use fmt_printf with the extracted
    // components of the time value.
    fmt_printf("%d-%02d-%02dT%02d:%02d:%02d-00:00\n",
               fmt_int(time_time_year(t)), fmt_int(time_time_month(t)), fmt_int(time_time_day(t)),
               fmt_int(time_time_hour(t)), fmt_int(time_time_minute(t)), fmt_int(time_time_second(t)));

    // Time parsing uses the same layout constants as formatting.
    time_time t1 = {0};
    so_error* err = time_parse(time_rfc3339, so_str("2012-11-01T22:08:41+00:00"), &t1);
    if (err != NULL) so_panic(err->msg);
    fmt_println(fmt_str(time_time_format(t1, buf, time_rfc3339)));

    // time_parse returns an error on malformed input.
    time_time bad = {0};
    err = time_parse(time_rfc3339, so_str("8:41PM"), &bad);
    fmt_println(fmt_err(err));
}
