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
    slog_logger_info(&log, "hello world", slog_cstr("user", "john"), slog_int("count", 42));

    // Debug messages are ignored at level INFO.
    slog_logger_debug(&log, "this won't be logged", slog_cstr("user", "john"));

    // Other attribute types include bool, float64, duration, time, and error.
    slog_logger_warn(&log, "retrying request", slog_bool("ok", false),
                     slog_duration("delay", 500 * time_millisecond));

    // The attributes are optional.
    slog_logger_error(&log, "something went wrong");
}
