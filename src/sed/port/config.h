/*
 * Micro OS — the answers of `configure` for sed 4.0.9, written by hand.
 *
 * There is no `configure` run here: the target is Micro OS, whose library is
 * not the library of the build machine, so a test program of autoconf would
 * be compiled and run against the wrong system. The answers are the ones
 * this system gives, read from `components/libc/user/include` of the tree.
 */
#ifndef MICRO_OS_SED_CONFIG_H
#define MICRO_OS_SED_CONFIG_H

/* The release and the version of its language that it implements. */
#define PACKAGE "sed"
#define PACKAGE_NAME "GNU sed"
#define PACKAGE_TARNAME "sed"
#define PACKAGE_VERSION "4.0.9"
#define PACKAGE_STRING "GNU sed 4.0.9"
#define PACKAGE_BUGREPORT "bonzini@gnu.org"
#define VERSION "4.0.9"
#define SED_FEATURE_VERSION "4.0"

/* The headers and the calls of the C library that this system has. */
#define STDC_HEADERS 1
#define HAVE_STRING_H 1
#define HAVE_STRINGS_H 1
#define HAVE_STDLIB_H 1
#define HAVE_UNISTD_H 1
#define HAVE_LIMITS_H 1
#define HAVE_STDARG_H 1
#define HAVE_STDDEF_H 1
#define HAVE_ERRNO_H 1
#define HAVE_SYS_TYPES_H 1
#define HAVE_SYS_STAT_H 1
#define HAVE_INTTYPES_H 1
#define HAVE_LOCALE_H 1

#define HAVE_ALLOCA 1
#define HAVE_ALLOCA_H 0
#define HAVE_MEMCHR 1
#define HAVE_MEMCMP 1
#define HAVE_MEMMOVE 1
#define HAVE_MEMCPY 1
#define HAVE_MEMSET 1
#define HAVE_STRCHR 1
#define HAVE_STRTOUL 1
#define HAVE_STRDUP 1
#define HAVE_STRERROR 1
#define HAVE_ISASCII 1
#define HAVE_ISATTY 1
#define HAVE_ISBLANK 1
#define HAVE_GETCWD 1
#define HAVE_SETLOCALE 1
#define HAVE_VPRINTF 1
#define HAVE_FCHMOD 1

/* The calls this system does not have, answered by the port or by a source
 * of the release that is compiled in their place. */
#define HAVE_STPCPY 0
#define HAVE_STRCASECMP 1
#define HAVE_MKSTEMP 1
#define HAVE_STRVERSCMP 0
#define HAVE_OBSTACK 0
#define HAVE_POPEN 1
#define HAVE_SETENV 1
#define HAVE_PUTENV 1
#define HAVE_MMAP 0
#define HAVE_MUNMAP 0

/* No locale of its own and no internationalization: the messages are the
 * English ones of the source. */
#define ENABLE_NLS 0
#define HAVE_DCGETTEXT 0
#define HAVE_GETTEXT 0
#define HAVE_ICONV 0
#define HAVE_NL_TYPES_H 0
#define HAVE_LANGINFO_CODESET 0
#define HAVE_LC_MESSAGES 0

/* No wide characters: the regex of the release is compiled as the
 * single-byte matcher of the C locale, which is the character set of this
 * system (see the `#if` of lib/regex_internal.h). */
#undef HAVE_WCHAR_H
#undef HAVE_WCTYPE_H
#undef HAVE_MBRTOWC
#undef HAVE_MBSTATE_T
#undef HAVE_WCRTOMB
#undef HAVE_WCSCOLL

/* One byte per character: the character set of this system is the C one.
 * glibc puts the number in <stdlib.h>; the library of a program does not
 * carry it, and the regex of the release reads it (`regcomp.c`). */
#define MB_CUR_MAX 1

#define RETSIGTYPE void

#endif /* MICRO_OS_SED_CONFIG_H */
