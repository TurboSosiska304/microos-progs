/*
 * Micro OS — the answers of `configure` for patch 2.5.4, written by hand.
 *
 * The release is from 1999 and asks a `configure` script which of the calls
 * of a Unix-like system the host has. There is no `configure` run here: the
 * target is Micro OS, whose library is not the library of the build machine,
 * so a test program of autoconf would be compiled and run against the wrong
 * system. The answers are therefore the ones this system gives, read from
 * `components/libc/user/include` of the tree:
 *
 *   - the POSIX headers and the C89 ones are there, so the sources take the
 *     `STDC_HEADERS` path and do not carry their own `malloc` or `getenv`;
 *   - `mkdir`, `rename`, `rmdir`, `memchr`, `strerror` are calls of the
 *     library, so the replacement sources of the release are not compiled;
 *   - there is no `<utime.h>`, no `pathconf` and no `tmpnam`: the port has a
 *     header and a `mktemp` of its own (`port/utime.h`, `patch_port.c`);
 *   - there is no `sigaction`, `sigprocmask` or `sigsetmask` (the ABI has
 *     `signal` and four signals), so util.c falls back to its own `sigset_t`
 *     and `signal`.
 *
 * `ED_PROGRAM` and `ed_PROGRAM` are what the Makefile of the release passes
 * on the command line; here they are the same value as a define.
 */
#ifndef MICRO_OS_PATCH_CONFIG_H
#define MICRO_OS_PATCH_CONFIG_H

/* The headers and the calls of the C library that this system has. */
#define STDC_HEADERS 1
#define HAVE_DECL_GETENV 1
#define HAVE_DIRENT_H 1
#define HAVE_FCNTL_H 1
#define HAVE_INTTYPES_H 1
#define HAVE_LIMITS_H 1
#define HAVE_STRING_H 1
#define HAVE_UNISTD_H 1
#define HAVE_LONG_FILE_NAMES 1

#define HAVE_ISASCII 1
#define HAVE_MEMCHR 1
#define HAVE_MEMCMP 1
#define HAVE_MKDIR 1
#define HAVE_RENAME 1
#define HAVE_RMDIR 1
#define HAVE_STRERROR 1
#define HAVE_VPRINTF 1

/* The calls this system does not have, answered by the port. */
#define HAVE_FSEEKO 0
#define HAVE_MKTEMP 1
#define HAVE_PATHCONF 0
#define HAVE_SETMODE 0
#define HAVE_STRUCT_UTIMBUF 0
#define HAVE_UTIME_H 0
#define HAVE_SIGACTION 0
#define HAVE_SIGPROCMASK 0
#define HAVE_SIGSETMASK 0
#define RETSIGTYPE void

/* The checks of the malloc and the realloc of the release: the library of a
 * program is an arena of the bss and both calls are of this system. */
#define HAVE_DONE_WORKING_MALLOC_CHECK 1
#define HAVE_DONE_WORKING_REALLOC_CHECK 1

/* Filesystems with a name of 14 characters and the DOS one are not this
 * machine: MicroFS, ext2 and FAT32 all give 255. */
#define HAVE_DOS_FILE_NAMES 0

/* The editor of an ed script (the `-e` mode). The shell of this system has
 * no `system()`; the port answers ENOSYS and the mode reports it. */
#define ed_PROGRAM "ed"

#endif /* MICRO_OS_PATCH_CONFIG_H */
