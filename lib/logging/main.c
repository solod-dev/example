// The slog package provides structured logging, writing records
// with a timestamp, level, message, and key-value attributes.

#include "so/os/os.h"
#include "so/slog/slog.h"

int main(void) {
    // Configure a text handler to write to standard output
    // anything with level INFO or higher.
    os_file out = os_stdout();
    slog_text_handler h = slog_new_text_handler(os_file_as_writer(&out), slog_level_info);
    slog_logger log = slog_new(slog_text_handler_as_handler(&h));

    // Log a message with two attributes: a string "user" and an integer "count".
    slog_attrs attrs = slog_attrs_of(slog_str(so_str("user"), so_str("john")),
                                     slog_int(so_str("count"), 42));
    slog_logger_info(&log, so_str("hello world"), attrs);

    // Debug messages are ignored at level INFO.
    attrs = slog_attrs_of(slog_str(so_str("user"), so_str("john")));
    slog_logger_debug(&log, so_str("this won't be logged"), attrs);

    // Other attribute types include bool, float64, duration, time, and error.
    attrs = slog_attrs_of(slog_bool(so_str("ok"), false),
                          slog_duration(so_str("delay"), 500 * time_millisecond));
    slog_logger_warn(&log, so_str("retrying request"), attrs);

    // Pass an empty slice when there are no attributes.
    slog_logger_error(&log, so_str("something went wrong"), (slog_attrs){0});
}
