#include "error.h"
#include "pswdgn.h"
#include "crypto.h"
#include "platform.h"
#include "writer.h"

#include <stdlib.h>

int main(int argc, char **argv) {
    platform_disable_core_dumps();

    struct pswdgn_opts opts;
    int parse_result = pswdgn_parse_args(argc, argv, &opts);

    if (parse_result == 1) {
        return EXIT_FAILURE;
    }
    if (parse_result == 2) {
        return EXIT_SUCCESS;
    }

    int all_flags_off = !(opts.lower || opts.upper || opts.digit || opts.symbol);
    int required_count = 0;
    if (all_flags_off) {
        required_count = 4; // all types will be included
    } else {
        required_count = opts.lower + opts.upper + opts.digit + opts.symbol;
    }

    if (opts.length <= 0) {
        error_length_invalid();
        return EXIT_FAILURE;
    }
    if (opts.length > MAX_LENGTH) {
        error_length_exceed_max(MAX_LENGTH);
        return EXIT_FAILURE;
    }
    if (opts.length < required_count) {
        error_length_mismatch(opts.length, required_count);
        return EXIT_FAILURE;
    }

    char password[MAX_LENGTH + 1];

    platform_init_signal_handler(password, opts.length);
    int urandom_fd = crypto_init(); // handle its own fatal errors

    pswdgn_generate(password, &opts, urandom_fd);
    writer_write_stdout(password, opts.length);
    writer_write_stdout("\n", 1);

    platform_secure_wipe(password, opts.length);
    crypto_close(urandom_fd);

    return EXIT_SUCCESS;
}
