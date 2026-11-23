/*
 * Micro OS — the calls GNU diffutils 2.8.1 asks of a Unix-like system and
 * this one answers differently.
 *
 * The release is written for a host of 2002: a program with a process of its
 * own, a `kill` addressed to any of them, and a `strtoumax` in its <inttypes.h>.
 * A program of this machine is one task in the window of the port, and two of
 * the three names are not in the ABI. Each one below is the shape the source
 * compiles against, with the answer this machine can give; a call that cannot
 * be answered says so with ENOSYS instead of pretending.
 */
#include <errno.h>
#include <stdint.h>
#include <stdlib.h>
#include <sys/types.h>
#include <unistd.h>

/* `c-stack.c` re-raises the signal it caught, and the only task a program may
 * signal is itself (the ABI has `signal`/`raise` and no `kill` of another
 * process). A pid of another task answers ENOSYS. */
int kill(pid_t pid, int number)
{
    if (pid == getpid() || pid == 0) {
        return raise(number);
    }

    errno = ENOSYS;
    return -1;
}

/* The release's <inttypes.h> of 2002 has `strtoumax`, because glibc had it.
 * This system's has the type `uintmax_t` and the call `strtoull`, and on
 * x86-64 the two are the same width (`__INTMAX_TYPE__` is a `long`), so the
 * conversion is the one of the library with the name the source asks for. */
uintmax_t strtoumax(const char *text, char **end, int base)
{
    return (uintmax_t)strtoull(text, end, base);
}
