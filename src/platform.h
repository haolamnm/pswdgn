#ifndef PLATFORM_H
#define PLATFORM_H

/**
 * @file platform.h
 * @brief os-level hardening functions
 *
 * provide functions for disabling core dumps, securely wiping memory,
 * and setting up signal handlers to wipe memory on termination
 */

#include <stddef.h>

/**
 * @brief disable core dumps for the current process
 *
 * uses setrlimit(RLIMIT_CORE) to prevent the OS from creating a
 * core dump if the process crashes, which could leak sensitive
 * data, like the password, to disk
 */
void platform_disable_core_dumps(void);

/**
 * @brief securely wipe a memory buffer with zeros
 *
 * overwrite the contents of the buffer with zeros
 * the "volatile" keyword is used to discourage the compiler from
 * optimizing away this operation
 *
 * @param buffer pointer to the buffer to wipe
 * @param size the length of the buffer in bytes
 */
void platform_secure_wipe(volatile void *buffer, size_t len);

/**
 * @brief setup signal handler for SIGINT and SIGTERM
 *
 * register a handler that will securely wipe a specified buffer
 * before the process exits upon receiving a termination signal
 *
 * @param buffer pointer to the buffer to wipe
 * @param len the length of the buffer in bytes
 */
void platform_init_signal_handler(volatile char *buffer, int len);

#endif // PLATFORM_H
