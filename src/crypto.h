#ifndef CRYPTO_H
#define CRYPTO_H

/**
 * @file crypto.h
 * @brief cryptographically secure random number generation
 *
 * provide functions to initialize CSPRNG, read from it securely,
 * and generate unbiased random numbers
 */

/**
 * @brief initalize the crypto module
 *
 * open /dev/urandom for reading the CSPRNG stream
 *
 * @return a file descriptor for /dev/urandom or exit on failure
 */
int crypto_init(void);

/**
 * @brief close the crypto module
 *
 * close the /dev/urandom file descriptor
 *
 * @param urandom_fd the file descriptor to close
 */
void crypto_close(int urandom_fd);

/**
 * @brief generate an unbiased random number in a range [0, max-1]
 *
 * implement rejection sampling using a 32-bit random value
 * to ensure a uniform distribution (unbiased modulo)
 *
 * @param urandom_fd the file descriptor for /dev/urandom
 * @param max the exclusive upper bound
 * @return an unsigned integer between 0 and max-1
 */
unsigned int crypto_random_number(int urandom_fd, unsigned int max);

/**
 * @brief perform a Fisher-Yates shuffle on a string
 *
 * randomly shuffles the characters in a C-string IN-PLACE
 *
 * @param urandom_fd the file descriptor for /dev/urandom
 * @param str the string buffer to shuffle
 * @param n the length of the string to shuffle
 */
void crypto_fisher_yates(int urandom_fd, char *str, int n);

#endif // CRYPTO_H
