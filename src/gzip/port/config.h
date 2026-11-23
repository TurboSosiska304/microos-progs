/*
 * Micro OS — the answers of `configure` for gzip 1.2.4, written by hand.
 *
 * The release of 1993 has no `config.h` and no `AC_CONFIG_HEADER`: its
 * `configure` script puts every answer into DEFS on the command line of the
 * Makefile (`-DSTDC_HEADERS -DHAVE_UNISTD_H -DDIRENT ...`). The port keeps the
 * same answers in this file and the build forces it into every source
 * (`-include port/config.h`), so the tree of the release stays byte for byte
 * and the answers are one readable file instead of a list of flags.
 *
 * Why the answers are these, read from the headers and the calls of the SDK
 * (`components/libc/user` of the kernel tree):
 *
 *   - `STDC_HEADERS` and `HAVE_UNISTD_H`: the C89 headers and <unistd.h> are
 *     there, so the sources take the standard path and the vintage `char
 *     *malloc();` declarations are not compiled;
 *   - `DIRENT`: `gzip -r` walks a directory with <dirent.h>, which is what
 *     this VFS has;
 *   - `PROTO` and `RETSIGTYPE void`: the compiler is a C89 one of 2026 and
 *     `signal` returns a handler, not int;
 *   - `NO_UTIME`: there is no `utime` in the ABI and no <utime.h> in the
 *     library; the filesystem writes the moment of a record and nothing can
 *     set it (`docs/porting-programs.md`). The release has this define for
 *     exactly such a host and takes it quietly: `gzip file` compresses and
 *     does not try to give the file the moment of the original. The moment
 *     still travels in the header (`time_stamp` comes from `stat`), so
 *     `gzip -l -v` shows it; a stub that answered ENOSYS would print
 *     "not implemented" beside every file instead;
 *   - `NO_CHOWN`: the machine has one owner and a file the task creates
 *     already belongs to it; the ABI has no `chown` at all. The release skips
 *     the copy of the owner, which would be a copy of a value that cannot
 *     differ;
 *   - `getopt.c` of the release is compiled, because `gzip` asks for
 *     `getopt_long` and the library has only `getopt`.
 *
 * The one flag the release names without asking is `O_EXCL`, in
 * `create_outfile`: the kernel of this system has no exclusive create and the
 * SDK's <fcntl.h> leaves the name undefined on purpose. gzip overwrites
 * nothing that is already there - its `check_ofname` refuses the name before
 * the create - so the port answers with a flag of zero and the program
 * behaves as it does on a machine whose create is not exclusive; the second
 * check is the release's own.
 */
#ifndef MICRO_OS_GZIP_CONFIG_H
#define MICRO_OS_GZIP_CONFIG_H

#define STDC_HEADERS 1
#define HAVE_UNISTD_H 1
#define DIRENT 1
#define PROTO 1
#define RETSIGTYPE void
#define NO_UTIME 1
#define NO_CHOWN 1

#include <fcntl.h>

#ifndef O_EXCL
#define O_EXCL 0
#endif

#endif /* MICRO_OS_GZIP_CONFIG_H */
