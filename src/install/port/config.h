#ifndef MICRO_OS_DD_CONFIG_H
#define MICRO_OS_DD_CONFIG_H
#define PACKAGE "fileutils"
#define VERSION "4.1"
#define LOCALEDIR "/usr/share/locale"
#define STDC_HEADERS 1
#define HAVE_STDLIB_H 1
#define HAVE_STRING_H 1
#define HAVE_STRINGS_H 1
#define HAVE_UNISTD_H 1
#define HAVE_FCNTL_H 1
#define HAVE_LIMITS_H 1
#define HAVE_SYS_PARAM_H 1
#define HAVE_SYS_TIME_H 1
#define HAVE_SYS_STAT_H 1
#define HAVE_SYS_TYPES_H 1
#define HAVE_TIME_H 1
#define HAVE_DIRENT_H 1
#define HAVE_MEMORY_H 1
#define HAVE_UTIME_H 0
#define HAVE_STRUCT_UTIMBUF 0
#define HAVE_GETPAGESIZE 1
#define HAVE_MEMCHR 1
#define HAVE_MEMCPY 1
#define HAVE_MEMSET 1
#define HAVE_STRERROR 1
#define HAVE_STRTOUL 1
#define HAVE_STRTOULL 1
#define HAVE_VPRINTF 1
#define HAVE_ALLOCA 1
#define HAVE_STDBOOL_H 1
#define HAVE_STDINT_H 1
#define HAVE_INTTYPES_H 1
#define HAVE_DECL_STRTOUL 1
#define HAVE_DECL_STRTOULL 1
#define HAVE_DECL_STRTOL 1
#define HAVE_DECL_GETENV 1
#define HAVE_DECL_STRERROR 1
#define HAVE_DECL_MEMCHR 1
#define HAVE_DECL_REALLOC 1
#define HAVE_DECL_MALLOC 1
#define HAVE_DECL_FREE 1
#define HAVE_DECL_LSEEK 1
#define HAVE_DECL__EXIT 1
#define HAVE_DECL___FPENDING 0
#define HAVE_DECL_STRERROR_R 0
#define HAVE_DONE_WORKING_MALLOC_CHECK 1
#define HAVE_DONE_WORKING_REALLOC_CHECK 1
#define HAVE_LONG_LONG 1
#define HAVE_UNSIGNED_LONG_LONG 1
#define HAVE_UINTMAX_T 1
#define HAVE_INTMAX_T 1
#define HAVE_INTTYPES_H_WITH_UINTMAX 1
#define HAVE_STDINT_H_WITH_UINTMAX 1
#define TIME_WITH_SYS_TIME 1
#define RETSIGTYPE void
#define ENABLE_NLS 0
#define HAVE_MBRTOWC 0
#define HAVE_WCHAR_H 0
#define HAVE_WCTYPE_H 0
#define HAVE_MBSINIT 0
#define HAVE_ISWPRINT 0
#define HAVE_MEMRCHR 0
#define HAVE_DECL_MEMRCHR 0
#define HAVE_DECL_STRNDUP 0
#define HAVE_DECL_STRSTR 1
#define HAVE_DECL_STPCPY 0
#define HAVE_DECL_MEMPCPY 0
#include <signal.h>
#ifndef SIGQUIT
#define SIGQUIT 3
#define GETGROUPS_T gid_t
#define rpl_lstat lstat
#define rpl_stat stat
#ifndef alloca
#define alloca __builtin_alloca
#endif
#endif
#ifndef SIGUSR1
#define SIGUSR1 10
#define rpl_lstat lstat
#define rpl_stat stat
#ifndef alloca
#define alloca __builtin_alloca
#endif
#endif
#ifndef SIGINFO
#define SIGINFO SIGUSR1
#define rpl_lstat lstat
#define rpl_stat stat
#ifndef alloca
#define alloca __builtin_alloca
#endif
#endif
typedef int mbstate_t;
struct utimbuf { long actime; long modtime; };
#define rpl_lstat lstat
#define rpl_stat stat
#ifndef alloca
#define alloca __builtin_alloca
#endif
#endif
