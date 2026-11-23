/*
 * Micro OS — the answers of `configure` for tar 1.13.25, written by hand.
 *
 * There is no `configure` run here: the target is Micro OS, whose library is
 * not the library of the build machine, so a test program of autoconf would
 * be compiled and run against the wrong system. The answers are the ones
 * this system gives, read from `components/libc/user/include` of the tree.
 */
#ifndef MICRO_OS_TAR_CONFIG_H
#define MICRO_OS_TAR_CONFIG_H

#define PACKAGE "tar"
#define VERSION "1.13.25"
#define _GNU_SOURCE 1

/* The archive with no `-f`: the standard output of a create and the standard
 * input of an extract, which is what "-" means to this release. */
#define DEFAULT_ARCHIVE "-"
#define DEFAULT_BLOCKING 20

/* The headers and the calls of the C library that this system has. */
#define STDC_HEADERS 1
#define HAVE_STRING_H 1
#define HAVE_STRINGS_H 1
#define HAVE_STDLIB_H 1
#define HAVE_STDDEF_H 1
#define HAVE_UNISTD_H 1
#define HAVE_LIMITS_H 1
#define HAVE_FCNTL_H 1
#define HAVE_INTTYPES_H 1
#define HAVE_DIRENT_H 1
#define HAVE_SYS_TYPES_H 1
#define HAVE_SYS_STAT_H 1
#define HAVE_SYS_TIME_H 1
#define HAVE_SYS_WAIT_H 1
#define HAVE_LOCALE_H 1
#define HAVE_TIME_H 1
#define TIME_WITH_SYS_TIME 1
#define HAVE_LONG_FILE_NAMES 1
#define HAVE_STDBOOL_H 1
#define HAVE_LONG_LONG 1
#define HAVE_UNSIGNED_LONG_LONG 1
#define D_INO_IN_DIRENT 1
#define HAVE_STRUCT_STAT_ST_BLKSIZE 1
#define HAVE_STRUCT_STAT_ST_BLOCKS 1

#define HAVE_ALLOCA 1
#define HAVE_ALLOCA_H 0
#define HAVE_GETCWD 1
#define HAVE_GETCWD_NULL 0
#define HAVE_GETEGID 1
#define HAVE_GETEUID 1
#define HAVE_GETGID 1
#define HAVE_GETUID 1
#define HAVE_GETPWUID 1
#define HAVE_GETGRGID 1
#define HAVE_ISASCII 1
#define HAVE_LSTAT 1
#define HAVE_MEMSET 1
#define HAVE_VPRINTF 1
#define HAVE_FTRUNCATE 1
#define HAVE_CLOCK_GETTIME 1
#define HAVE_USLEEP 1
#define HAVE_READLINK 1
#define HAVE_RENAME 1
#define HAVE_RMDIR 1
#define HAVE_SETENV 1
#define HAVE_PUTENV 1
#define HAVE_SETLOCALE 1
#define HAVE_STRCASECMP 1
#define HAVE_STRNCASECMP 1
#define HAVE_STRDUP 1
#define HAVE_STRERROR 1
#define HAVE_STRSTR 1
#define HAVE_STRTOL 1
#define HAVE_STRTOUL 1
#define HAVE_STRTOULL 1
#define HAVE_WAITPID 1

#define HAVE_DECL_FREE 1
#define HAVE_DECL_GETENV 1
#define HAVE_DECL_GETGRGID 1
#define HAVE_DECL_GETPWUID 1
#define HAVE_DECL_MALLOC 1
#define HAVE_DECL_STRTOUL 1
#define HAVE_DECL_STRTOULL 1
#define HAVE_DECL_STRERROR_R 0

/* The calls this system does not have. */
#define HAVE_FSYNC 0
#define HAVE_FNMATCH 0
#define HAVE_FCHDIR 0
#define HAVE_MKFIFO 0
#define HAVE_MKNOD 0
#define HAVE_SYMLINK 0
#define HAVE_SELECT 0
#define HAVE_POLL 0
#define HAVE_LCHOWN 0
#define HAVE_PATHCONF 0
#define HAVE_TSEARCH 0
#define HAVE_UTIME_H 0
#define HAVE_MKDIR 1
#define HAVE_MEMORY_H 0
#define HAVE_SYS_PARAM_H 1
#define HAVE_MAJOR 0
#define MAJOR_IN_SYSMACROS 1
#define major_t int
#define minor_t int

/* No internationalization and no wide characters: the messages are the
 * English ones of the source and the character set is the C one. */
#define ENABLE_NLS 0
#define HAVE_GETTEXT 0
#define HAVE_DCGETTEXT 0
#define HAVE_ICONV 0
#define HAVE_LANGINFO_CODESET 0
#define HAVE_LC_MESSAGES 0
#define HAVE_NL_TYPES_H 0
#undef HAVE_WCHAR_H
#undef HAVE_WCTYPE_H
#undef HAVE_MBRTOWC
#undef HAVE_MBSINIT

/* The checks of the allocator of the release: the library of a program is
 * an arena of the bss and both calls of this system are the ones it wants. */
#define HAVE_DONE_WORKING_MALLOC_CHECK 1
#define HAVE_DONE_WORKING_REALLOC_CHECK 1

/* The widest integer of the source: <stdint.h> of this system has the type,
 * and the calls that read it are wrappers of the port (`port/tar_port.c`). */
#define HAVE_STRTOIMAX 1
#define HAVE_STRTOUMAX 1

/* A character is a byte: there is no <wchar.h>, and `configure` answers the
 * type of a state of a multibyte character with `int`. The one branch of the
 * release that names it (the quoting of a non-C locale) is not reached. */
#define mbstate_t int

/* This system has no ENXIO: a name that is not a device fails with ENOTDIR or
 * ENOENT. The number is free in kernel/errno.h and is used only in a
 * comparison of the flush of a write, which the kernel never answers. */
#define ENXIO 6

#define PROTOTYPES 1
/* The library of a program declares `getline` and `getdelim` (see
 * lib/getline.h). */
#define MICRO_OS_STDIO_DECLARES_GETLINE 1

#define RETSIGTYPE void

#endif /* MICRO_OS_TAR_CONFIG_H */
