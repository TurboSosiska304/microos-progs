/*
 * Micro OS — the answers of `configure` for GNU diffutils 2.8.1, written by
 * hand.
 *
 * The release is from 2002 and its `configure` script asks the host which of
 * the calls of a Unix-like system it has by compiling and running a test
 * program. There is no such run here: the target is Micro OS, whose library is
 * not the library of the build machine, so a test program of autoconf would
 * be compiled and run against the wrong system. Every answer below is the one
 * this system gives, read from the headers and the library of the SDK
 * (`components/libc/user` of the kernel tree):
 *
 *   - the POSIX headers and the C89 ones are there, so the sources take the
 *     `STDC_HEADERS` path and do not carry their own `malloc`, `memchr` or
 *     `strchr`;
 *   - `memchr`, `memcpy`, `memset`, `strcasecmp`, `strerror`, `strftime`,
 *     `waitpid` and `fnmatch` are calls of the library, and the release's
 *     replacement sources of them are not compiled. The two exceptions are
 *     `fnmatch` and the regular expressions: the <fnmatch.h> of this system
 *     has neither `FNM_LEADING_DIR` nor `FNM_CASEFOLD`, which diff uses for
 *     `-x` and `-i` on file names, and its <regex.h> is the POSIX interface
 *     while diff speaks the GNU one (`re_compile_pattern`, `re_search`, the
 *     `fastmap` of a pattern). Both implementations travel with the release
 *     (`lib/fnmatch.c`, `lib/regex.c`) and are compiled, which is why their
 *     two headers are in the patch;
 *   - `utime` and `chown` are not calls of the ABI (the filesystem owns the
 *     moment of a record and the machine has one owner) and `kill`/`raise` is
 *     the pair a program has: those three are the port's own file
 *     (`port/diff_port.c`). `strtoumax` is not in the library either and the
 *     port answers it with `strtoull`, which is the same width on this
 *     machine;
 *   - there is no `fork` of a program that becomes another one: ADR 0005
 *     gives `fork` a task with a copy of the address space, and a `vfork`
 *     that shares it does not exist. `diff -l` (paginate through `pr`) asks
 *     for both and for a child that `execl`s `pr`; the release then takes its
 *     `popen` path, and `popen` of this library answers ENOSYS. The mode says
 *     so instead of pretending, and `pr` is not on the machine today in any
 *     case.
 *
 * `DEFAULT_DIFF_PROGRAM`, `DEFAULT_EDITOR_PROGRAM` and `PR_PROGRAM` are the
 * values the Makefile of the release passes on the command line; here they are
 * the names of this system's directories, and `LOCALEDIR` is the value the
 * Makefile passes for the message catalogs (there is no NLS here).
 *
 * A define that is absent is a `#undef` of config.hin: the sources test some
 * of them with `#if HAVE_X` and others with `#if defined HAVE_X`, so "no" is
 * the absence of the name and not a zero.
 */
#ifndef MICRO_OS_DIFF_CONFIG_H
#define MICRO_OS_DIFF_CONFIG_H

#define PACKAGE "diffutils"
#define PACKAGE_NAME "GNU diffutils"
#define PACKAGE_TARNAME "diffutils"
#define PACKAGE_VERSION "2.8.1"
#define PACKAGE_STRING "GNU diffutils 2.8.1"
#define PACKAGE_BUGREPORT "bug-gnu-utils@gnu.org"

#define DEFAULT_DIFF_PROGRAM "/usr/bin/diff"
#define DEFAULT_EDITOR_PROGRAM "ed"
#define PR_PROGRAM "/usr/bin/pr"
#define LOCALEDIR "/usr/share/locale"

/* The headers of the C library that this system has. */
#define STDC_HEADERS 1
#define PROTOTYPES 1
#define HAVE_STDBOOL_H 1
#define HAVE_DIRENT_H 1
#define HAVE_FCNTL_H 1
#define HAVE_INTTYPES_H 1
#define HAVE_LIMITS_H 1
#define HAVE_LOCALE_H 1
#define HAVE_STDDEF_H 1
#define HAVE_STDINT_H 1
#define HAVE_STDLIB_H 1
#define HAVE_STRING_H 1
#define HAVE_STRINGS_H 1
#define HAVE_SYS_STAT_H 1
#define HAVE_SYS_TIME_H 1
#define HAVE_SYS_TYPES_H 1
#define HAVE_SYS_WAIT_H 1
#define HAVE_TIME_H 1
#define HAVE_UNISTD_H 1

/* The calls of the library. */
#define HAVE_ALLOCA 1
#define HAVE_CLOCK_GETTIME 1
#define HAVE_DUP2 1
#define HAVE_GETTIMEOFDAY 1
#define HAVE_ISASCII 1
#define HAVE_MEMCHR 1
#define HAVE_MEMCPY 1
#define HAVE_MEMSET 1
#define HAVE_SETLOCALE 1
#define HAVE_STRCASECMP 1
#define HAVE_STRCHR 1
#define HAVE_STRERROR 1
#define HAVE_STRFTIME 1
#define HAVE_STRTOUL 1
#define HAVE_STRTOULL 1
#define HAVE_WAITPID 1
#define HAVE_VPRINTF 1

/* The declarations the library carries, which the release would declare for
 * itself on a host of 1989. */
#define HAVE_DECL_GETENV 1
#define HAVE_DECL_STRERROR 1
#define HAVE_DECL_STRTOL 1
#define HAVE_DECL_STRTOUL 1
#define HAVE_DECL_STRTOULL 1

/* The types and the members of a structure. */
#define HAVE_LONG_LONG 1
#define HAVE_UNSIGNED_LONG_LONG 1
#define HAVE_STRUCT_STAT_ST_BLKSIZE 1
#define HAVE_STRUCT_STAT_ST_RDEV 1
#define HAVE_C_VARRAYS 1
#define HAVE_C_BACKSLASH_A 1
#define ST_MTIM_NSEC tv_nsec
#define TIME_WITH_SYS_TIME 1
#define RETSIGTYPE void

/* The checks of the malloc and the realloc of the release: the library of a
 * program is an arena of the bss and both calls are of this system. */
#define HAVE_DONE_WORKING_MALLOC_CHECK 1
#define HAVE_DONE_WORKING_REALLOC_CHECK 1

/* `jm_FUNC_GNU_STRFTIME` of the release: the library's `strftime` has no
 * nanoseconds, and diff prints the moment of a CDF record with them. The
 * release's own strftime is compiled under the name `nstrftime`, which is
 * what src/context.c calls. */
#define my_strftime nstrftime

#endif /* MICRO_OS_DIFF_CONFIG_H */
