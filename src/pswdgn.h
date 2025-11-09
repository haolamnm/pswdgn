#ifndef PSWDGN_H
#define PSWDGN_H

/**
 * @file pswdgn.h
 * @brief core password generation logic and option parsing
 */

// Define character sets
extern const char *LOWERCASE;
extern const char *UPPERCASE;
extern const char *DIGITS;
extern const char *SYMBOLS;

// Define default and maximum lengths
#define DEFAULT_LENGTH 16
#define MAX_LENGTH 4096

/**
 * @brief hold the parsed command-line options
 */
struct pswdgn_opts {
    int length;
    int lower;
    int upper;
    int digit;
    int symbol;
};

/**
 * @brief parses command-line arguments
 *
 * populates the opts structure based on argc and argv
 * handles --help and invalid options by printing messages
 * to stderr via the output module
 *
 * @param argc argument count from main()
 * @param argv argument vector from main()
 * @param opts a pointer to the options struct to populate
 * @return 0 on success, 1 on error, 2 if --help was printed
 */
int pswdgn_parse_args(int argc, char **argv, struct pswdgn_opts *opts);

/**
 * @brief generate the password
 *
 * fills the provided buffer with a securely generated password
 * based on the provided options
 *
 * @param buffer the buffer to write the password into
 * @param opts the options specifying password content
 * @param urandom_fd the file descriptor for /dev/urandom
 */
void pswdgn_generate(char *buffer, const struct pswdgn_opts *opts, int urandom_fd);

#endif // PSWDGN_H
