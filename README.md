# pswdgn

Trying to acheive somewhat secure-hardening password generator.

- Ensure unpredictablility by using the CSPRNG (`/dev/urandom`).
- Ensure unbiased number by using secure rejection sampling with 32 bits.
- Use stack allocation to avoid memory fragmentation.
- Use the Fisher-Yates shuffle algorithm to ensure a uniform character distribution.
- Disable core dumps. Ensure no raw password in core dump.
- Ensure no stdio buffering by using `write` syscall.
- Ensure no escape by having the signal handler.
- Verify mathematical theory with tests.
- Compile the source code with security flags.

```bash
# easy Compile
make PROFILE=release
```
