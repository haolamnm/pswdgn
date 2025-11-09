#include "crypto.h"
#include "error.h"

#include <fcntl.h>
#include <unistd.h>
#include <limits.h>

/**
 * @brief swap two characters
 * @param a pointer to the first character
 * @param b pointer to the second character
 */
static void swap(char *a, char *b) {
    char temp = *a;
    *a = *b;
    *b = temp;
}

int crypto_init(void) {
    int fd = open("/dev/urandom", O_RDONLY);
    if (fd < 0) {
        error_fatal("fatal: could not open /dev/urandom\n");
    }
    return fd;
}

void crypto_close(int urandom_fd) {
    if (urandom_fd >= 0) {
        close(urandom_fd);
    }
}

unsigned int crypto_random_number(int urandom_fd, unsigned int max) {
    if (max <= 1) {
        return 0;
    }
    unsigned int rand_val;
    ssize_t bytes_read;

    // Calculate the largest multiple of "max" that fits in 32 bits
    // Any random value >= floor is biased and must be rejected
    unsigned int floor = (UINT_MAX / max) * max;

    do {
        bytes_read = read(urandom_fd, &rand_val, sizeof(rand_val));
        if (bytes_read != sizeof(rand_val)) {
            error_fatal("fatal: could not read from /dev/urandom\n");
        }
    } while (rand_val >= floor); // rejection sampling

    return rand_val % max;
}

void crypto_fisher_yates(int urandom_fd, char *str, int n) {
    for (int i = n - 1; i > 0; i--) {
        // Get a random index j such that 0 <= j <= i
        int j = crypto_random_number(urandom_fd, i + 1);
        swap(&str[i], &str[j]);
    }
}
