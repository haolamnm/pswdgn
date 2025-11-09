#include "pswdgn.h"
#include "crypto.h"
#include "writer.h"

#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include <getopt.h>

// Define the character sets
const char *LOWERCASE = "abcdefghijklmnopqrstuvwxyz";
const char *UPPERCASE = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
const char *DIGITS = "0123456789";
const char *SYMBOLS = "~!@#$%^&*()-_+={}[];:,.?/";
#define MAX_CHARSET_LEN 256

/**
 * @brief get a random character from a given charset
 *
 * @param urandom_fd file descriptor for /dev/urandom
 * @param charset the null-terminated string to select from
 * @return a random character from the set
 */
static char random_char(int urandom_fd, const char* charset) {
    int len = strlen(charset);
    if (len == 0) {
        return '\0';
    }
    return charset[crypto_random_number(urandom_fd, len)];
}

/**
 * @brief print the help message for the tool
 *
 * @param prog_name the program name, can be accessed with argv[0]
 */
static void print_usage(const char *prog_name) {
    char buffer[256];
    snprintf(buffer, sizeof(buffer), "Usage: %s [options]\n\n", prog_name);
    writer_write_stderr(buffer);

    writer_write_stderr("Options:\n");
    snprintf(
        buffer, sizeof(buffer),
        "  -l, --length=NUM   Specify the password length (default: %d).\n",
        DEFAULT_LENGTH
    );
    writer_write_stderr(buffer);
    writer_write_stderr("      --lower        Include lowercase characters.\n");
    writer_write_stderr("      --upper        Include uppercase characters.\n");
    writer_write_stderr("      --digit        Include digit characters.\n");
    writer_write_stderr("      --symbol       Include symbol characters.\n");
    writer_write_stderr("  -h, --help         Display this help message.\n\n");
    writer_write_stderr("If no character types are specified, all types are included by default.\n");
}

int pswdgn_parse_args(int argc, char **argv, struct pswdgn_opts *opts) {
    // Initialize defaults
    opts->length = DEFAULT_LENGTH;
    opts->lower = 0;
    opts->upper = 0;
    opts->digit = 0;
    opts->symbol = 0;

    static struct option long_options[] = {
        {"lower", no_argument, NULL, 1},
        {"upper", no_argument, NULL, 1},
        {"digit", no_argument, NULL, 1},
        {"symbol", no_argument, NULL, 1},
        {"length", required_argument, 0, 'l'},
        {"help", no_argument, 0, 'h'},
        {0, 0, 0, 0}
    };

    int c;
    while (1) {
        int option_index = 0;
        c = getopt_long(argc, argv, "l:h", long_options, &option_index);
        if (c == -1) break;

        switch (c) {
            case 0: // long option flag was set
                break;
            case 'l':
                opts->length = atoi(optarg);
                break;
            case 'h':
                print_usage(argv[0]);
                return 2; // signal --help was used
            case '?':
                print_usage(argv[0]);
                return 1; // signal error
            default:
                abort(); // should not happen
        }
    }
    return 0; // success
}

void pswdgn_generate(char *buffer, const struct pswdgn_opts *opts, int urandom_fd) {
    // Stack-allocated charset buffer
    char charset[MAX_CHARSET_LEN];
    charset[0] = '\0';

    int pass_index = 0;
    int required_count = 0;

    // Use local flags to handle the "all flags off" case
    int use_lower = opts->lower;
    int use_upper = opts->upper;
    int use_digit = opts->digit;
    int use_symbol = opts->symbol;

    if (!(use_lower || use_upper || use_digit || use_symbol)) {
        use_lower = 1;
        use_upper = 1;
        use_digit = 1;
        use_symbol = 1;
    }

    // 1. Ensure required character sets are included
    // At the same time, build the full charset string
    if (use_lower)  {
        buffer[pass_index++] = random_char(urandom_fd, LOWERCASE);
        strcat(charset, LOWERCASE);
        required_count++;
    }
    if (use_upper)  {
        buffer[pass_index++] = random_char(urandom_fd, UPPERCASE);
        strcat(charset, UPPERCASE);
        required_count++;
    }
    if (use_digit)  {
        buffer[pass_index++] = random_char(urandom_fd, DIGITS);
        strcat(charset, DIGITS);
        required_count++;
    }
    if (use_symbol) {
        buffer[pass_index++] = random_char(urandom_fd, SYMBOLS);
        strcat(charset, SYMBOLS);
        required_count++;
    }

    // 2. Fill the rest of the password
    while (pass_index < opts->length) {
        buffer[pass_index++] = random_char(urandom_fd, charset);
    }
    buffer[opts->length] = '\0';

    // 3. Shuffle the entire password
    crypto_fisher_yates(urandom_fd, buffer, opts->length);
    buffer[opts->length] = '\0'; // ensure null-termination again since it was in-place
}
