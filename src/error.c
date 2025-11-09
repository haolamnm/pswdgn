#include "error.h"
#include "writer.h"

#include <unistd.h>
#include <stdio.h>

void error_fatal(const char *msg) {
    writer_write_stderr(msg);
    _exit(2);
}

void error_length_mismatch(int len, int req) {
    char buffer[256];
    snprintf(
        buffer, sizeof(buffer),
        "error: length (%d) is too short for required character types (%d)\n",
        len, req
    );
    writer_write_stderr(buffer);
}

void error_length_invalid(void) {
    writer_write_stderr("error: length must be a positive number\n");
}

void error_length_exceed_max(long max) {
    char buffer[256];
    snprintf(
        buffer, sizeof(buffer),
        "error: length exceeds maximum allowed length (%ld)\n",
        max
    );
    writer_write_stderr(buffer);
}
