#!/bin/sh
#
# Micro OS — build one package of this repository with the SDK and sign it.
#
#     sh build.sh <name> <version> [--sdk <dir>] [--key <file>]
#
# The pipeline of a package (docs/porting-gpl.md of the kernel tree):
#
#   1. sources/<name>-<version>.tar.gz   the exact bytes of the release, which
#                                        are the bytes `source_sha256` names;
#   2. sources/<name>-<version>.patch    the hunks the port takes, in order;
#   3. src/<name>/port/                  the files the port adds;
#   4. build/<name>-<version>/           the unpacked tree, the patch applied,
#                                        and the objects;
#   5. <name>-<version>-x86_64.mox       the image at the root of the
#      <name>-<version>-x86_64.mox.sig   repository and its signature.
#
# Only the SDK is used: `make sdk` of a kernel tree writes
# build-sdk/microos-sdk/<version>/ and this script compiles with the flags and
# the headers of that directory, links with its link_program.sh and signs with
# its microos_sign. Nothing of the kernel's sources is read: a program of this
# repository is built the way a machine without a checkout builds it.
#
# The SDK is found in $MICROOS_SDK, else in $MICROOS_KERNEL/build-sdk (the
# kernel defaults to ../Micro_OS, the same sibling the Makefile names). The
# key is $MICROOS_PROGS_KEY, else ~/.config/microos/keys/microos-progs.key.
set -eu

ROOT=$(cd "$(dirname "$0")" && pwd)
BASE=0x02000000
MACHINE=x86_64
COMPILER=${CC:-cc}

usage()
{
    echo "usage: $0 <name> <version> [--sdk <dir>] [--key <file>]" >&2
    exit 2
}

die()
{
    echo "build: $*" >&2
    exit 1
}

name=
version=
sdk=${MICROOS_SDK:-}
key=${MICROOS_PROGS_KEY:-$HOME/.config/microos/keys/microos-progs.key}

while [ "$#" -gt 0 ]; do
    case "$1" in
        --sdk)
            [ "$#" -ge 2 ] || usage
            sdk=$2
            shift 2
            ;;
        --key)
            [ "$#" -ge 2 ] || usage
            key=$2
            shift 2
            ;;
        -h|--help)
            usage
            ;;
        -*)
            echo "$0: unknown option: $1" >&2
            usage
            ;;
        *)
            if [ -z "$name" ]; then
                name=$1
            elif [ -z "$version" ]; then
                version=$1
            else
                usage
            fi
            shift
            ;;
    esac
done

[ -n "$name" ] && [ -n "$version" ] || usage

# The SDK: one directory with share/microos-toolchain.cmake in it. A tree
# holds one per version; the newest wins when the variable names the parent.
if [ -z "$sdk" ]; then
    kernel=${MICROOS_KERNEL:-$ROOT/../Micro_OS}
    [ -d "$kernel/build-sdk/microos-sdk" ] ||
        die "no SDK: run 'make sdk' in $kernel, or pass --sdk <dir>"
    for candidate in "$kernel"/build-sdk/microos-sdk/*/; do
        [ -f "$candidate/share/microos-toolchain.cmake" ] && sdk=${candidate%/}
    done
    [ -n "$sdk" ] || die "no SDK under $kernel/build-sdk/microos-sdk"
fi

[ -f "$sdk/share/microos-toolchain.cmake" ] ||
    die "$sdk is not an SDK (no share/microos-toolchain.cmake)"
sdk=$(cd "$sdk" && pwd)
compiler_include=$($COMPILER -print-file-name=include)
[ -d "$compiler_include" ] ||
    die "$COMPILER names no directory of its own headers"

tarball=$ROOT/sources/$name-$version.tar.gz
patchfile=$ROOT/sources/$name-$version.patch
[ -f "$tarball" ] || die "no $tarball"
[ -f "$patchfile" ] || die "no $patchfile"

# The recipe of one package: the directory of the tarball, the file of the
# port layer, the sources of the image, the directories they live in (the
# root of the release, or src/ and lib/ of it) and the flags they need beyond
# the ones of the SDK.
search=.
includes=
case "$name" in
patch)
    srcdir=patch-$version
    portfile=patch_port
    sources="addext argmatch backupfile basename error getopt1 getopt inp \
        maketime partime patch pch quotearg quotesys util version xmalloc"
    # The release is C89 and old-style: its `char *malloc ();` is a conflict
    # under the default dialect of a compiler of 2026, and `-std=gnu89` is the
    # dialect it was written in. HAVE_CONFIG_H makes it read port/config.h.
    # -Drename=patch_rename is the wrapper of a name the kernel of 1.4.0-rc1
    # does not resolve when it is relative (port/patch_port.c).
    extra="-DHAVE_CONFIG_H=1 -std=gnu89 -Drename=patch_rename"
    ;;
diff)
    # The release keeps its fifteen sources in src/ and the library it brings
    # in lib/; the child `.c` of an inttostr is an include of another file and
    # is not compiled on its own. `-std=gnu89` is the dialect of 2002: the
    # release defines its functions the old way and types `bool` as `int` on a
    # host without <stdbool.h>. HAVE_CONFIG_H makes it read port/config.h.
    srcdir=diffutils-$version
    portfile=diff_port
    search=". src lib"
    includes="src lib"
    sources="analyze context diff dir ed ifdef io normal side util version \
        basename c-stack cmpbuf error exclude exitfail freesoft fnmatch getopt \
        getopt1 hard-locale imaxtostr offtostr prepargs posixver quotesys regex \
        setmode strftime umaxtostr xmalloc xstrtoumax"
    extra="-DHAVE_CONFIG_H=1 -std=gnu89"
    ;;
gzip)
    # The release of 1993 has no config.h: its answers are DEFS on the command
    # line. The port keeps them in port/config.h and forces the file into every
    # source; the name is relative to the working directory of the build, which
    # the loop below sets to the tree it compiles. `getopt.c` is compiled
    # because gzip asks for `getopt_long`, and the library has only `getopt`.
    # There is no C file of the port: the two calls this system lacks (`utime`,
    # `chown`) are the two the release has a define for (NO_UTIME, NO_CHOWN).
    srcdir=gzip-$version
    portfile=
    sources="gzip zip deflate trees bits unzip inflate util crypt lzw unlzw \
        unpack unlzh getopt"
    extra="-std=gnu89 -include port/config.h"
    ;;
*)
    die "$name has no recipe in build.sh"
    ;;
esac

work=$ROOT/build/$name-$version
rm -rf "$work"
mkdir -p "$work/src" "$work/obj"

echo "build: $name $version from $tarball"
tar xzf "$tarball" -C "$work/src"
# A tarball of GNU keeps its files read-only; the patch writes them.
chmod -R u+w "$work/src"
[ -d "$work/src/$srcdir" ] ||
    die "$tarball does not hold $srcdir"

# The tarball is upstream; the patch is the port. The tree the build reads is
# the two together, which is what makes a rebuild of the release possible
# years later from the files this repository keeps.
(
    cd "$work/src"
    patch -p1 --batch --forward --silent < "$patchfile"
)
[ -d "$ROOT/src/$name/port" ] || die "no src/$name/port"
cp -R "$ROOT/src/$name/port" "$work/src/$srcdir/port"

# The tree of the release is the working directory of the compile: a source
# that names a file beside itself (`#include "regex.h"`, `-include
# port/config.h`) finds the one the patch or the port put there.
cd "$work/src/$srcdir"

# The flags of the SDK README's recipe, with the port's includes in front of
# the SDK's: a header of the port shadows the one of the library. A release
# with its sources under src/ and its library under lib/ names those two
# directories too, in the order the Makefile of the release uses.
compile()
{
    source_file=$1
    object_file=$2
    set -- -Os -ffreestanding -nostdinc \
        -isystem "$sdk/include" -isystem "$compiler_include" \
        -march=x86-64 -mno-red-zone -fno-pic -fno-pie -fno-stack-protector \
        -fno-asynchronous-unwind-tables -fno-merge-constants \
        -ffunction-sections -fdata-sections -mgeneral-regs-only \
        -I"$work/src/$srcdir" -I"$work/src/$srcdir/port"
    for dir in $includes; do
        set -- "$@" -I"$work/src/$srcdir/$dir"
    done
    # shellcheck disable=SC2086  # $extra is a list of words on purpose
    $COMPILER "$@" $extra -c "$source_file" -o "$object_file"
}

echo "build: $($COMPILER --version 2>/dev/null | head -n 1)"
for source in $sources; do
    file=
    for dir in $search; do
        # A dot is the root of the release: the path of a source is the tree
        # and the name, with no "./" in it, because the compiler writes the
        # name it was given into `__FILE__` of an assertion of the release.
        if [ "$dir" = . ]; then
            candidate=$work/src/$srcdir/$source.c
        else
            candidate=$work/src/$srcdir/$dir/$source.c
        fi
        if [ -f "$candidate" ]; then
            file=$candidate
            break
        fi
    done
    [ -n "$file" ] || die "the tree of $srcdir has no $source.c"
    compile "$file" "$work/obj/$source.o"
done
if [ -n "$portfile" ]; then
    compile "$work/src/$srcdir/port/$portfile.c" "$work/obj/$portfile.o"
fi

image=$name-$version-$MACHINE.mox
sh "$sdk/bin/link_program.sh" \
    --cc "$COMPILER" \
    --script "$sdk/lib/program.ld" \
    --entry _start \
    --out "$ROOT/$image" \
    --elf "$work/$name-$version-$MACHINE.elf" \
    --base "$BASE" \
    --arch x86-64 \
    --mkprog "$sdk/bin/mkprog.sh" \
    -- -Wl,--gc-sections "$work"/obj/*.o "$sdk/lib/crt0.o" \
    "$sdk/lib/libmicroos_user.a"

[ -f "$key" ] || die "the key $key is not there: pass --key <file>"
"$sdk/bin/microos_sign" sign-file --key "$key" \
    --in "$ROOT/$image" --sig "$ROOT/$image.sig"
"$sdk/bin/microos_sign" verify-file --pub "$ROOT/keys/microos-progs.pub" \
    --sig "$ROOT/$image.sig" "$ROOT/$image"

echo "build: $image $(wc -c < "$ROOT/$image") bytes, $(sha256sum "$ROOT/$image" | cut -d' ' -f1)"
echo "build: next, meta/$image.json and 'make index'"
