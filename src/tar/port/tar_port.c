/*
 * Micro OS — the calls tar 1.13.25 asks of a Unix-like system and this one
 * answers differently.
 *
 * The release is written for a host with `<utime.h>`, `mknod`, `fscanf` of a
 * file, `chown`, and the `exec` family of a C library. A program of this
 * system has the calls of the ABI of 1.4 and the library built on it; each
 * name below is the shape the source compiles against, and the ones that
 * cannot be answered say so with ENOSYS instead of pretending.
 */
#include <errno.h>
#include <fcntl.h>
#include <inttypes.h>
#include <stdarg.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <sys/time.h>
#include <sys/types.h>
#include <time.h>
#include <unistd.h>

#include "prog.h"
#include "utime.h"

/*
 * `-p`, the restore of a creation and the extraction of every archive give a
 * file the moment the archive carries. This system has no call for it: the
 * filesystem owns the moment of a record, it is the moment the record was
 * written, and the ABI answers ENOSYS for `utimes` (docs/porting-programs.md
 * names it as the shape of this system).
 *
 * The request is therefore answered with the moment the file already has, and
 * not with an error. An error here is not a file that failed to be written:
 * it is a moment of another machine, or of 1970, that this filesystem cannot
 * store, and tar counts it as a failed extraction of every member. The file
 * is where the caller asked for it, with its name, its mode and its bytes,
 * and `tar xmf` is the same extraction with the moment left alone.
 */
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

    if (utimes(path, times == NULL ? NULL : tv) == 0) {
        return 0;
    }

    return (errno == ENOSYS) ? 0 : -1;
}

/* The VFS has a name and a type per object and no device number, and the ABI
 * has no `mknod`; `system.h` of the release spells `mkfifo` as a `mknod`
 * with S_IFIFO. An archive that holds a FIFO is reported as not extractable
 * here, which is the truth of this machine. */
int mknod(const char *path, mode_t mode, dev_t device)
{
    (void)path;
    (void)mode;
    (void)device;

    errno = ENOSYS;
    return -1;
}

/* The old name of `open` with O_CREAT|O_TRUNC: the source of 1999 uses it in
 * the opening of an archive and the library has only `open`. */
int creat(const char *path, mode_t mode)
{
    return open(path, O_WRONLY | O_CREAT | O_TRUNC, mode);
}

/* `dup` is `dup2` on the first descriptor that is free. The library has the
 * call with two numbers and not the one with one; a caller of `dup` in tar
 * (the pipe of a compress program) wants any free number above the three. */
int dup(int descriptor)
{
    int candidate;

    for (candidate = 3; candidate < 64; candidate++) {
        if (dup2(descriptor, candidate) >= 0) {
            return candidate;
        }
        if (errno != EBADF) {
            return -1;
        }
    }

    errno = EMFILE;
    return -1;
}

/* A signal to this task: the ABI has `signal`/`raise` and no `kill` of a
 * process, and the only task a program may signal is itself (the cleanup of
 * a compress child asks for that). A pid of another task answers ENOSYS. */
int kill(int pid, int number)
{
    if (pid == getpid() || pid == 0) {
        return raise(number);
    }

    errno = ENOSYS;
    return -1;
}

/* The one owner of the machine: the id of the user is the one the library
 * reports, and the effective one is the same. The group is the same zero of
 * every record of the VFS (components/libc/user/src/pwd.c). */
uid_t geteuid(void)
{
    return getuid();
}

gid_t getgid(void)
{
    return 0;
}

gid_t getegid(void)
{
    return 0;
}

/* There is no privilege to drop and no other user to become: a program of
 * this system runs as the one user of the machine. The remote shell of
 * `--rsh-command` is the one caller, and the machine has no `rsh` either. */
int setuid(uid_t uid)
{
    (void)uid;

    errno = ENOSYS;
    return -1;
}

int setgid(gid_t gid)
{
    (void)gid;

    errno = ENOSYS;
    return -1;
}

/*
 * The owner of an extracted file (`-p`).
 *
 * The VFS carries one owner per record and no group, so the call of the ABI
 * takes the id and nothing else; the group of the archive is not a thing this
 * machine can store and is not pretended. `prog.h` is the door of a program
 * to the table of the system calls, which is how the library itself reaches
 * `chown`; the library of a program does not carry the wrapper.
 *
 * The name is made absolute first, as `__ulibc_path` does for the library's
 * own calls: the filesystem of the port looks up a path from the root, and a
 * relative name answers EINVAL (`rename` had the same gap in 1.4.0-rc1, see
 * src/patch/port/patch_port.c). The `-p` of an extraction names the file it
 * has just written, so the program is the one that has to spell it out.
 */
/*
 * The path with the components of "." and ".." folded away, which is what
 * the resolver of the library does before it hands a name to the kernel
 * (`components/libc/user/src/path.c`). The VFS looks a name up from the root
 * and has no notion of the two special entries, and an archive of another
 * system names its members "./a.txt".
 */
static void normalize_name(const char *name, char *out, size_t size)
{
    size_t used = 0;

    if (size == 0) {
        return;
    }

    out[0] = '\0';

    while (*name != '\0') {
        const char *slash;
        size_t length;

        while (*name == '/') {
            name++;
        }
        if (*name == '\0') {
            break;
        }

        slash = strchr(name, '/');
        length = (slash != NULL) ? (size_t)(slash - name) : strlen(name);

        if (length == 1 && name[0] == '.') {
            /* A component of "." is this directory. */
        } else if (length == 2 && name[0] == '.' && name[1] == '.') {
            /* ".." goes back: the last component leaves the path. */
            while (used > 0 && out[used - 1] != '/') {
                used--;
            }
            if (used > 0) {
                used--;
            }
            out[used] = '\0';
        } else if (used + 1u + length + 1u <= size) {
            out[used++] = '/';
            memcpy(out + used, name, length);
            used += length;
            out[used] = '\0';
        }

        name += length;
    }

    if (used == 0 && size >= 2) {
        out[0] = '/';
        out[1] = '\0';
    }
}

static void absolute_name(const char *name, char *out, size_t size)
{
    char cwd[256];
    char joined[512];

    if (name[0] == '/' || getcwd(cwd, sizeof(cwd)) == NULL) {
        snprintf(joined, sizeof(joined), "%s", name);
    } else if (strcmp(cwd, "/") == 0) {
        snprintf(joined, sizeof(joined), "/%s", name);
    } else {
        snprintf(joined, sizeof(joined), "%s/%s", cwd, name);
    }

    normalize_name(joined, out, size);
}

int chown(const char *path, uid_t owner, gid_t group)
{
    char target[512];
    long result;

    (void)group;

    absolute_name(path, target, sizeof(target));

    result = prog_call(KSYS_CHOWN, (long)(unsigned long)target, (long)owner, 0, 0, 0, 0);
    if (result < 0) {
        errno = (int)-result;
        return -1;
    }

    return 0;
}

/* The VFS has no links: a hard link of an archive is reported as not
 * extractable here, and the name it would share is not made. */
int link(const char *from, const char *to)
{
    (void)from;
    (void)to;

    errno = ENOSYS;
    return -1;
}

/* The shell is the kernel's and a program cannot start one: there is no
 * `popen` of a shell command in this ABI (a pipe from a program does not
 * exist yet, docs/porting-programs.md). The volume script and the compress
 * program are the two callers. */
int system(const char *command)
{
    (void)command;

    errno = ENOSYS;
    return -1;
}

/*
 * `execl` and `execlp` of the standard library, which carries only `execve`
 * and `execvp`.
 *
 * The arguments of the variable part are the vector of the new program, and
 * `execvp` of this library is the one that decides the path: a name with a
 * slash is the file itself, and a name without one is a program of `/bin`.
 * Execl and execlp therefore differ only in the name the source writes, and
 * both end in the same call. A list longer than the vector is a call with
 * E2BIG, not a silent truncation.
 */
#define EXEC_ARGS_MAX 32

static int exec_from_list(const char *file, const char *arg, va_list args)
{
    char *argv[EXEC_ARGS_MAX];
    int count = 0;

    if (file == NULL || arg == NULL) {
        errno = EINVAL;
        return -1;
    }

    while (arg != NULL) {
        if (count == EXEC_ARGS_MAX - 1) {
            errno = E2BIG;
            return -1;
        }
        argv[count++] = (char *)arg;
        arg = va_arg(args, const char *);
    }
    argv[count] = NULL;

    return execvp(file, argv);
}

int execl(const char *path, const char *arg, ...)
{
    va_list args;
    int result;

    va_start(args, arg);
    result = exec_from_list(path, arg, args);
    va_end(args);

    return result;
}

int execlp(const char *file, const char *arg, ...)
{
    va_list args;
    int result;

    va_start(args, arg);
    result = exec_from_list(file, arg, args);
    va_end(args);

    return result;
}

/* The widest integer of the standard library, which this library does not
 * carry: the `long long` of this compiler is the width of `intmax_t` on
 * x86-64, and the release reads its sizes through these two calls. */
intmax_t strtoimax(const char *text, char **end, int base)
{
    return (intmax_t)strtoll(text, end, base);
}

uintmax_t strtoumax(const char *text, char **end, int base)
{
    return (uintmax_t)strtoull(text, end, base);
}
