# BUILD — patch 2.5.4, x86_64, ABI 2 (K_EXEC_VERSION of Micro OS 1.4)
#
# The image at the root of this repository is the work of one command, run
# from the root of a checkout of microos-progs:
#
#     sh build.sh patch 2.5.4
#
# It unpacks sources/patch-2.5.4.tar.gz, applies sources/patch-2.5.4.patch,
# copies src/patch/port over the tree and builds it with the SDK of Micro OS:
#
#     make sdk            # in the kernel tree; writes build-sdk/microos-sdk/<ver>/
#     sh build.sh patch 2.5.4 --sdk <kernel>/build-sdk/microos-sdk/<ver>
#
# The compiler is the host's (gcc or clang of x86-64 Linux) used as a
# freestanding compiler; the flags are the recipe of the SDK's share/README.md
# with the two the release needs:
#
#     -DHAVE_CONFIG_H=1 -std=gnu89     port/config.h, and the dialect of 1999
#
# The link is the SDK's bin/link_program.sh with lib/program.ld, lib/crt0.o and
# lib/libmicroos_user.a, and the signature is the SDK's bin/microos_sign with
# the key of this repository:
#
#     <sdk>/bin/microos_sign sign-file --key ~/.config/microos/keys/microos-progs.key \
#         --in patch-2.5.4-x86_64.mox --sig patch-2.5.4-x86_64.mox.sig
#
# There is no `configure` step and no Makefile of the release: the build of
# this machine is the one command above, and the tree it reads is the tarball
# and the patch, which are the two files beside this one.
name=patch
version=2.5.4
machine=x86_64
abi=2
sdk=1.4.0-rc1
