/*
 * Micro OS — the calls patch 2.5.4 asks of a Unix-like system and this one
 * answers differently.
 *
 * The release is written for a host with `system()`, `fork()` of a shell, a
 * `<utime.h>` and a `mktemp()`. A program of this system has none of them: it
 * is one task in the window of the port, and the shell of the machine is the
 * kernel's, not a `/bin/sh` behind a fork. Each name below is the shape the
 * source compiles against; the ones that cannot be answered say so with
 * ENOSYS instead of pretending, and the mode of patch that needs them (`-e`,
 * which feeds an ed script) reports the failure to the person who asked.
 */
#include <errno.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <sys/time.h>
#include <time.h>
#include <unistd.h>

#include "utime.h"

/* The sources of the release are compiled with -Drename=patch_rename (see the
 * wrapper at the end of this file); this file calls the library's rename. */
#undef rename

/* `-T` / `-Z` ask patch to give the file the moment of the diff. This system
 * has no call for it (the filesystem owns the moment and the ABI answers
 * ENOSYS for `utimes`), so the answer is the honest one: the caller says the
 * time of the file was not set instead of believing a timestamp of 1970. */
int utime(const char *path, const struct utimbuf *times)
{
    struct timeval tv[2];

    if (times == NULL) {
        tv[0].tv_sec = 0;
        tv[0].tv_usec = 0;
    } else {
        tv[0].tv_sec = times->actime;
        tv[0].tv_usec = 0;
        tv[1].tv_sec = times->modtime;
        tv[1].tv_usec = 0;
    }

    return utimes(path, times == NULL ? NULL : tv);
}

/* The shell is the kernel's and a program cannot start one: there is no
 * `popen` and no `system` in the ABI (a pipe from a program does not exist
 * yet, docs/porting-programs.md). The `-e` mode of patch is the one caller. */
int system(const char *command)
{
    (void)command;

    errno = ENOSYS;
    return -1;
}

/* patch wants a name for a temporary file in $TMPDIR (or /tmp). There is no
 * `tmpnam` in the library, so the six X are filled from the counter of the
 * task and the clock, and a name that is already taken is tried again. The
 * file is opened with O_EXCL by patch itself, which is the race that matters;
 * this only has to be a name nobody has. */
char *mktemp(char *name)
{
    static const char alphabet[] = "abcdefghijklmnopqrstuvwxyz0123456789";
    size_t length = strlen(name);
    unsigned attempt;

    if (length < 6 || strcmp(name + length - 6, "XXXXXX") != 0) {
        name[0] = '\0';
        return name;
    }

    for (attempt = 0; attempt < 64u; attempt++) {
        unsigned base = (unsigned)getpid() + (unsigned)uptime() * 7u + attempt * 41u;
        size_t i;

        for (i = 0; i < 6; i++) {
            name[length - 6 + i] = alphabet[(base >> (i * 5)) % 36u];
        }
        if (access(name, F_OK) != 0) {
            break;
        }
    }

    return name;
}

/* The one owner of the machine: the id of the user is the one the library
 * reports, and the effective one is the same. `patch` asks it to know whether
 * it may keep a file it is replacing. */
uid_t geteuid(void)
{
    return getuid();
}

/* `setbuf` is the standard's "use this buffer or none": the streams of this
 * library are not buffered (`setvbuf` is accepted and keeps no buffer), so
 * the call has nothing to do and says nothing. */
void setbuf(FILE *stream, char *buffer)
{
    (void)stream;
    (void)buffer;
}

/* The old name of `open` with O_CREAT|O_TRUNC: the source of 1999 uses it in
 * the move of a patched file, and the library has only `open`. */
int creat(const char *path, mode_t mode)
{
    return open(path, O_WRONLY | O_CREAT | O_TRUNC, mode);
}

/* A signal to this task: the ABI has `signal`/`raise` and no `kill` of a
 * process, and the only task a program may signal is itself (util.c asks for
 * that before it exits with the signal of a fatal error). A pid of another
 * task answers ENOSYS. */
int kill(int pid, int number)
{
    if (pid == getpid() || pid == 0) {
        return raise(number);
    }

    errno = ENOSYS;
    return -1;
}

/*
 * The rename of this platform with a relative name.
 *
 * The kernel of 1.4.0-rc1 resolves a relative name for `open`, `stat` and
 * `unlink`, and answers EINVAL for the destination of a `rename` that is not
 * a path from the root: patch moves its output into place with a rename, so
 * `patch -p0 one.txt one.diff` would leave the file untouched and the port
 * would look broken. The port puts the cwd the shell handed the program in
 * front of both names, which is the path the source means, and keeps the
 * answer of the call. A kernel that resolves the two names itself makes this
 * wrapper a call of the library with two absolute names, which is the same
 * call.
 *
 * The sources are compiled with -Drename=patch_rename (build.sh), and the
 * `#undef` above makes this file see the library's own name.
 */
static void absolute_name(const char *name, char *out, size_t size)
{
    char cwd[256];

    if (name[0] == '/' || getcwd(cwd, sizeof(cwd)) == NULL) {
        snprintf(out, size, "%s", name);
        return;
    }

    if (strcmp(cwd, "/") == 0) {
        snprintf(out, size, "/%s", name);
        return;
    }

    snprintf(out, size, "%s/%s", cwd, name);
}

int patch_rename(const char *from, const char *to)
{
    char source[512];
    char target[512];

    absolute_name(from, source, sizeof(source));
    absolute_name(to, target, sizeof(target));

    return rename(source, target);
}
