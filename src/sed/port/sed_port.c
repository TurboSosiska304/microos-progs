/*
 * Micro OS — `mkstemp`, which the library of a program does not carry.
 *
 * The release has a `mkstemp` of its own (lib/mkstemp.c) and it is right on a
 * system with `O_EXCL`: the open fails when the name is taken, and the loop
 * tries another. This system has no `O_EXCL` (the flags of `fcntl.h` are the
 * ones the ABI has, and the kernel has no bit for it), so the open would
 * always succeed on the first name and `sed -i` would write to a name anybody
 * could have made first.
 *
 * The name is therefore checked with `access` before the open. Two tasks can
 * still race for the same name, and this is the honest limit of the ABI, not
 * a property of this port: the program runs as one task of the window, and a
 * name it just checked is a name nobody else of the machine invents.
 * `temp_file_template` builds "TMPDIR/sedXXXXXX", so the six letters below
 * stay inside one directory and the name has the shape the caller asked for.
 */
#include <errno.h>
#include <fcntl.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>

int mkstemp(char *template)
{
    static const char alphabet[] =
        "0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz";
    size_t length = strlen(template);
    unsigned attempt;

    if (length < 6 || strcmp(template + length - 6, "XXXXXX") != 0) {
        errno = EINVAL;
        return -1;
    }

    for (attempt = 0; attempt < 4096u; attempt++) {
        unsigned base = (unsigned)getpid() * 2654435761u
                        + (unsigned)uptime() * 40503u + attempt;
        size_t i;

        for (i = 0; i < 6; i++) {
            template[length - 6 + i] = alphabet[base % 62u];
            base /= 62u;
        }
        if (access(template, F_OK) != 0) {
            return open(template, O_CREAT | O_RDWR, 0600);
        }
    }

    errno = EEXIST;
    return -1;
}
