# BUILD — sed 4.0.9, x86_64, ABI 2 (K_EXEC_VERSION of Micro OS 1.4)
#
# The image at the root of this repository is the work of one command, run
# from the root of a checkout of microos-progs:
#
#     sh build.sh sed 4.0.9
#
# It unpacks sources/sed-4.0.9.tar.gz, applies sources/sed-4.0.9.patch, copies
# src/sed/port over the tree and builds it with the SDK of Micro OS:
#
#     make sdk            # in the kernel tree; writes build-sdk/microos-sdk/<ver>/
#     sh build.sh sed 4.0.9 --sdk <kernel>/build-sdk/microos-sdk/<ver>
#
# The compiler is the host's (gcc or clang of x86-64 Linux) used as a
# freestanding compiler; the flags are the recipe of the SDK's share/README.md
# with the three the release needs:
#
#     -DHAVE_CONFIG_H=1 -std=gnu89 -Ilib
#
# The link is the SDK's bin/link_program.sh with lib/program.ld, lib/crt0.o and
# lib/libmicroos_user.a, and the signature is the SDK's bin/microos_sign with
# the key of this repository:
#
#     <sdk>/bin/microos_sign sign-file --key ~/.config/microos/keys/microos-progs.key \
#         --in sed-4.0.9-x86_64.mox --sig sed-4.0.9-x86_64.mox.sig
#
# There is no `configure` step and no Makefile of the release: the build of
# this machine is the one command above, and the tree it reads is the tarball
# and the patch, which are the two files beside this one.
name=sed
version=4.0.9
machine=x86_64
abi=2
sdk=1.4.0-rc1
