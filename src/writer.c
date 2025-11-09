#include "writer.h"

#include <unistd.h>
#include <string.h>

void writer_write_stdout(const char *buffer, size_t len) {
    if (write(STDOUT_FILENO, buffer, len) != (ssize_t)len) {
        writer_write_stderr("error: failed to write password to stdout\n");
    }
}

void writer_write_stderr(const char *msg) {
    if (write(STDERR_FILENO, msg, strlen(msg))) {
        // ignore write error to stderr, as there's no reasonable
        // way to report an error about reporting an errors
    }
}
