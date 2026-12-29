// A common requirement in programs is getting the number of
// seconds, milliseconds, or nanoseconds since the Unix epoch.

#include "so/fmt/fmt.h"
#include "so/time/time.h"

int main(void) {
    // The format function writes into a caller-provided buffer, so we
    // allocate one large enough for any supported layout and reuse it below.
    so_byte abuf[time_max_format_len];
    so_bytes buf = so_make_slice(so_bytes, abuf);

    // Use unix, unix_milli, or unix_nano to get elapsed time since the Unix
    // epoch in seconds, milliseconds, or nanoseconds, respectively.
    time_time now = time_now();
    so_string s = time_time_format(now, buf, time_rfc3339_nano);
    fmt_println(fmt_str(s));
    fmt_printf("sec since epoch = %v\n", fmt_int(time_time_unix(now)));
    fmt_printf("ms  since epoch = %v\n", fmt_int(time_time_unix_milli(now)));
    fmt_printf("ns  since epoch = %v\n", fmt_int(time_time_unix_nano(now)));

    // You can also convert integer seconds or nanoseconds
    // since the epoch into the corresponding time instance.
    time_time unix_now = time_unix(time_time_unix(now), 0);
    s = time_time_format(unix_now, buf, time_rfc3339_nano);
    fmt_println(fmt_str(s));

    time_time unix_nano_now = time_unix(0, time_time_unix_nano(now));
    s = time_time_format(unix_nano_now, buf, time_rfc3339_nano);
    fmt_println(fmt_str(s));
}
