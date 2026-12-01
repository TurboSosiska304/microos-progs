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

/* `kill` is in the SDK since the libc gained it; `strtoumax` still is not,
 * and on x86-64 `uintmax_t` is `unsigned long`, so the library's `strtoull`
 * is the same conversion with the name the release asks for. */
uintmax_t strtoumax(const char *text, char **end, int base)
{
    return (uintmax_t)strtoull(text, end, base);
}
