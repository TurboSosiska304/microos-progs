# BUILD — gzip 1.2.4, x86_64, ABI 2 (K_EXEC_VERSION of Micro OS 1.4)
#
# The image at the root of this repository is the work of one command, run
# from the root of a checkout of microos-progs:
#
#     sh build.sh gzip 1.2.4
#
# It unpacks sources/gzip-1.2.4.tar.gz, applies sources/gzip-1.2.4.patch,
# copies src/gzip/port over the tree and builds it with the SDK of Micro OS:
#
#     make sdk            # in the kernel tree; writes build-sdk/microos-sdk/<ver>/
#     sh build.sh gzip 1.2.4 --sdk <kernel>/build-sdk/microos-sdk/<ver>
#
# The compiler is the host's (gcc or clang of x86-64 Linux) used as a
# freestanding compiler; the flags are the recipe of the SDK's share/README.md
# with the two the release needs:
#
#     -std=gnu89                  the dialect of 1993
#     -include port/config.h      the answers of `configure`, which this
#                                 release keeps in DEFS on the command line
#                                 and has no config.h for
#
# The release has no Makefile here: `configure` of 1993 is an autoconf of the
# first generation that decides every answer by compiling a program of the
# build host. The sources are the ones of its Makefile.in (gzip.c zip.c
# deflate.c trees.c bits.c unzip.c inflate.c util.c crypt.c lzw.c unlzw.c
# unpack.c unlzh.c getopt.c); match.S, the assembler of the `-9` deflate for
# i386, is not compiled: the C one is the portable path and the SDK's compiler
# is not the assembler of 1993.
#
# The link is the SDK's bin/link_program.sh with lib/program.ld, lib/crt0.o and
# lib/libmicroos_user.a, and the signature is the SDK's bin/microos_sign with
# the key of this repository:
#
#     <sdk>/bin/microos_sign sign-file --key ~/.config/microos/keys/microos-progs.key \
#         --in gzip-1.2.4-x86_64.mox --sig gzip-1.2.4-x86_64.mox.sig
#
# The scripts of the release beside the program (gunzip, zcat, zgrep, zless,
# znew) are shell scripts for a machine with a shell and a pipe between
# programs; this system has neither for a program, so the package is the
# command itself (`gzip -d` is gunzip).
name=gzip
version=1.2.4
machine=x86_64
abi=2
sdk=1.4.0-rc1
