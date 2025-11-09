#ifndef WRITER_H
#define WRITER_H

/**
 * @file writer.h
 * @brief secure and unbuffered write functions
 *
 * provide functions for writing to stdout and stderr
 * using raw "write" syscall to avoid stdio buffering
 */

#include <stddef.h>

/**
 * @brief write a buffer to stdout (fd 1)
 *
 * @param buffer the buffer to write
 * @param len the number of bytes to write
 */
void writer_write_stdout(const char *buffer, size_t len);

/**
 * @brief write a null-terminated string to stderr (fd 2)
 *
 * @param msg the null-terminated C-string to write
 */
void writer_write_stderr(const char *msg);

#endif // WRITER_H
