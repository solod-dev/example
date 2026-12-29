// The time package provides time-related types and functions.

#include "so/fmt/fmt.h"
#include "so/time/time.h"

int main(void) {
    // Pre-allocate a buffer for string formatting.
    so_byte abuf[64];
    so_bytes buf = so_make_slice(so_bytes, abuf);

    // Get the current time in UTC.
    time_time now = time_now();
    so_string s = time_time_format(now, buf, time_rfc3339);
    fmt_printf("now = %s\n", fmt_str(s));

    // Build a time struct by providing the year, month, day, etc.
    // You can also provide a UTC offset in seconds.
    time_time then = time_date(2026, 12, 1, 12, 34, 56, 0, time_utc);
    s = time_time_format(then, buf, time_rfc3339);
    fmt_printf("then = %s\n", fmt_str(s));

    // Extract the various components of the time value.
    fmt_printf("now year = %v\n", fmt_int(time_time_year(now)));
    fmt_printf("now month = %v\n", fmt_int(time_time_month(now)));
    fmt_printf("now day = %v\n", fmt_int(time_time_day(now)));
    fmt_printf("now hour = %v\n", fmt_int(time_time_hour(now)));
    fmt_printf("now minute = %v\n", fmt_int(time_time_minute(now)));
    fmt_printf("now second = %v\n", fmt_int(time_time_second(now)));
    fmt_printf("now nano = %v\n", fmt_int(time_time_nanosecond(now)));

    // Weekday returns 0 for Sunday, 1 for Monday, and so on.
    fmt_printf("now weekday = %v\n", fmt_int(time_time_weekday(now)));

    // Compare two times to check if the first one happens before,
    // after, or at the same time as the second.
    bool before = time_time_before(then, now);
    fmt_printf("then before now = %v\n", fmt_bool(before));
    bool after = time_time_after(then, now);
    fmt_printf("then after now = %v\n", fmt_bool(after));
    bool equal = time_time_equal(then, now);
    fmt_printf("then equal now = %v\n", fmt_bool(equal));

    // Subtracting two times returns a time_duration representing
    // the interval between two times.
    time_duration diff = time_time_sub(now, then);
    fmt_printf("diff (now - then) = %v\n", fmt_str(time_duration_string(diff, buf)));

    // Calculate the duration length in different units.
    fmt_printf("diff hours = %v\n", fmt_float(time_duration_hours(diff)));
    fmt_printf("diff minutes = %v\n", fmt_float(time_duration_minutes(diff)));
    fmt_printf("diff seconds = %v\n", fmt_float(time_duration_seconds(diff)));

    // Add a duration to a time to advance it by a given duration
    // (or go back by using a negative duration).
    time_time t1 = time_time_add(then, diff);
    s = time_time_format(t1, buf, time_rfc3339);
    fmt_printf("then + diff = %s\n", fmt_str(s));
    time_time t2 = time_time_add(then, -diff);
    s = time_time_format(t2, buf, time_rfc3339);
    fmt_printf("then - diff = %s\n", fmt_str(s));
}
