# BUILD — diff 2.8.1 (GNU diffutils), x86_64, ABI 2 (K_EXEC_VERSION of Micro OS 1.4)
#
# The image at the root of this repository is the work of one command, run
# from the root of a checkout of microos-progs:
#
#     sh build.sh diff 2.8.1
#
# It unpacks sources/diff-2.8.1.tar.gz - the release of GNU diffutils 2.8.1,
# byte for byte, under its own name diffutils-2.8.1 - applies
# sources/diff-2.8.1.patch, copies src/diff/port over the tree and builds it
# with the SDK of Micro OS:
#
#     make sdk            # in the kernel tree; writes build-sdk/microos-sdk/<ver>/
#     sh build.sh diff 2.8.1 --sdk <kernel>/build-sdk/microos-sdk/<ver>
#
# The compiler is the host's (gcc or clang of x86-64 Linux) used as a
# freestanding compiler; the flags are the recipe of the SDK's share/README.md
# with the two the release needs:
#
#     -DHAVE_CONFIG_H=1     port/config.h, the answers of `configure`
#     -std=gnu89            the dialect of 2002: old-style definitions, and
#                           `char *malloc ();` in a header of the release
#
# The release has no Makefile here: `configure` of 2002 links and runs a test
# program with the library of the build host, which is not the library of this
# machine. The sources are the ones of the release's src/Makefile.am for `diff`
# and of its lib/Makefile.am for libdiffutils.a, in the order the two lists
# name them; build.sh finds each one in src/ and lib/ of the tree.
#
# The link is the SDK's bin/link_program.sh with lib/program.ld, lib/crt0.o and
# lib/libmicroos_user.a, and the signature is the SDK's bin/microos_sign with
# the key of this repository:
#
#     <sdk>/bin/microos_sign sign-file --key ~/.config/microos/keys/microos-progs.key \
#         --in diff-2.8.1-x86_64.mox --sig diff-2.8.1-x86_64.mox.sig
#
# The other programs of the release (cmp, diff3, sdiff) are not built: this
# package is `diff`, the one the milestone asks for, and the other three want
# a process served by a pipe (`cmp` does not, and is the next one to add).
name=diff
version=2.8.1
machine=x86_64
abi=2
sdk=1.4.0-rc1
