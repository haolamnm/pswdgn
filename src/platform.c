#include "platform.h"
#include "writer.h"

#include <unistd.h>
#include <string.h>
#include <signal.h>
#include <sys/resource.h>

static volatile char *gw_buffer = NULL;
static volatile int gw_len = 0;

/**
 * @brief the actual signal handler function
 *
 * this function is not intended to call directly
 * it securely wipes the buffer pointed by gw_buffer
 *
 * @param signum the signal number received
 */
 static void secure_exit_handler(int signum) {
     if (gw_buffer) {
         platform_secure_wipe((void *)gw_buffer, gw_len);
     }
     _exit(128 + signum);
 }

 void platform_init_signal_handler(volatile char *buffer, int len) {
     gw_buffer = buffer;
     gw_len = len;
     signal(SIGINT, secure_exit_handler);
     signal(SIGTERM, secure_exit_handler);
 }

 void platform_disable_core_dumps(void) {
     struct rlimit core_limit;
     core_limit.rlim_cur = 0; // soft limit
     core_limit.rlim_max = 0; // hard limit

     if (setrlimit(RLIMIT_CORE, &core_limit) != 0) {
         writer_write_stderr("warning: could not disable core dumps\n");
     }
 }

 void platform_secure_wipe(volatile void *buffer, size_t len) {
     memset((void *)buffer, 0, len);
 }
