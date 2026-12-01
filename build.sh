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
BASE=0x10000000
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
# port layer, the subdirectories of the release that hold headers the build
# reads, the sources of the image and the flags they need beyond the ones of
# the SDK.
subdirs=
float=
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
sed)
    srcdir=sed-$version
    portfile=sed_port
    # `lib/` holds `regex_.h`, `obstack.h` and `strverscmp.h`; the release is
    # built with `-Ilib` by its own Makefile.
    subdirs=lib
    sources="sed/compile sed/execute sed/fmt sed/regexp sed/sed \
        lib/getopt lib/getopt1 lib/obstack lib/regex lib/strverscmp lib/utils"
    extra="-DHAVE_CONFIG_H=1 -std=gnu89"
    ;;
tar)
    srcdir=tar-$version
    portfile=tar_port
    # `lib/` and `src/` hold the headers of the library and of the program.
    subdirs="lib src"
    sources="src/buffer src/compare src/create src/delete src/extract \
        src/incremen src/list src/mangle src/misc src/names src/rtapelib \
        src/tar src/update \
        lib/addext lib/argmatch lib/backupfile lib/basename lib/dirname \
        lib/error lib/exclude lib/fnmatch lib/full-write lib/getdate \
        lib/getopt lib/getopt1 lib/getstr lib/hash lib/human lib/modechange \
        lib/msleep lib/prepargs lib/print-copyr lib/quotearg lib/safe-read \
        lib/save-cwd lib/savedir lib/unicodeio lib/xgetcwd lib/xmalloc \
        lib/xstrdup lib/xstrtoimax lib/xstrtoul lib/xstrtoumax"
    extra="-DHAVE_CONFIG_H=1 -std=gnu89"
    # `human.c` formats a size with a `double` and `hash.c` prints a
    # percentage. The port turns the XMM registers and the x87 unit on for
    # ring 3 (ports/port_x86_64/loader32.S) and the scheduler saves neither,
    # which is safe because `execve` waits for the program that runs; a
    # program with numbers of its own is therefore built without
    # -mgeneral-regs-only (share/README.md of the SDK, MICROOS_FLOAT).
    float=yes
    ;;
diff)
    # The release keeps its fifteen sources in src/ and the library it brings
    # in lib/; the child `.c` of an inttostr is an include of another file and
    # is not compiled on its own. `-std=gnu89` is the dialect of 2002.
    srcdir=diffutils-$version
    portfile=diff_port
    subdirs="src lib"
    sources="src/analyze src/context src/diff src/dir src/ed src/ifdef src/io \
        src/normal src/side src/util src/version \
        lib/basename lib/c-stack lib/cmpbuf lib/error lib/exclude lib/exitfail \
        lib/freesoft lib/fnmatch lib/getopt lib/getopt1 lib/hard-locale \
        lib/imaxtostr lib/offtostr lib/prepargs lib/posixver lib/quotesys \
        lib/regex lib/setmode lib/strftime lib/umaxtostr lib/xmalloc \
        lib/xstrtoumax"
    extra="-DHAVE_CONFIG_H=1 -std=gnu89"
    ;;
gzip)
    # The release of 1993 has no config.h: its answers are DEFS on the command
    # line, and the port keeps them in port/config.h, forced into every source.
    srcdir=gzip-$version
    portfile=
    sources="gzip zip deflate trees bits unzip inflate util crypt lzw unlzw \
        unpack unlzh getopt"
    extra="-std=gnu89 -include port/config.h"
    ;;
dd)
    # Fileutils 4.1 (2001), GPL-2.0-or-later. dd needs the lib layer for
    # getopt/quotearg/xstrtol/human/long-options; human.c uses double, so the
    # image is built with float (same as tar).
    srcdir=fileutils-$version
    portfile=dd_port
    subdirs="lib src"
    sources="src/dd lib/closeout lib/error lib/getopt lib/getopt1 lib/human \
        lib/long-options lib/quote lib/quotearg lib/safe-read lib/xmalloc \
        lib/xstrtol lib/xstrtoumax lib/xstrtoul lib/version-etc lib/full-write \
        lib/argmatch lib/basename lib/dirname lib/stripslash lib/xstrdup \
        lib/stripslash"
    extra="-DHAVE_CONFIG_H=1 -std=gnu89"
    float=yes
    ;;
sync)
    # Fileutils 4.1 (2001), GPL-2.0-or-later. A tiny program: the port stubs
    # the lib layer (closeout/long-options/error) so sync.c compiles alone.
    srcdir=fileutils-$version
    portfile=sync_port
    subdirs="lib src"
    sources="src/sync"
    extra="-DHAVE_CONFIG_H=1 -std=gnu89"
    ;;
touch)
    # Fileutils 4.1. Needs getdate/posixtm for -d parsing; utime() stubbed in
    # port (Micro OS owns file times).
    srcdir=fileutils-$version
    portfile=touch_port
    subdirs="lib src"
    sources="src/touch lib/closeout lib/error lib/getopt lib/getopt1 lib/getdate \
        lib/posixtm lib/argmatch lib/quote lib/quotearg lib/safe-read \
        lib/long-options lib/version-etc lib/xmalloc lib/xstrdup lib/xstrtol \
        lib/xstrtoul lib/xstrtoumax lib/full-write lib/basename lib/dirname \
        lib/stripslash"
    extra="-DHAVE_CONFIG_H=1 -std=gnu89"
    float=yes
    ;;
du)
    # Fileutils 4.1. Walks directories and sums st_blocks/st_size.
    srcdir=fileutils-$version
    portfile=du_port
    subdirs="lib src"
    sources="src/du lib/closeout lib/error lib/getopt lib/getopt1 lib/human \
        lib/quote lib/quotearg lib/safe-read lib/long-options lib/version-etc \
        lib/xmalloc lib/xstrdup lib/xstrtol lib/xstrtoul lib/xstrtoumax \
        lib/full-write lib/argmatch lib/basename lib/dirname lib/stripslash \
        lib/exclude lib/savedir lib/save-cwd lib/xgetcwd"
    extra="-DHAVE_CONFIG_H=1 -std=gnu89"
    float=yes
    ;;
install)
    # Fileutils 4.1. install copies files and sets mode/owner; pulls copy.c.
    srcdir=fileutils-$version
    portfile=install_port
    subdirs="lib src"
    sources="src/install src/copy src/cp-hash lib/closeout lib/error lib/getopt \
        lib/getopt1 lib/long-options lib/version-etc lib/xmalloc lib/xstrdup \
        lib/xstrtol lib/xstrtoul lib/xstrtoumax lib/full-write lib/argmatch \
        lib/basename lib/dirname lib/stripslash lib/quote lib/quotearg \
        lib/safe-read lib/backupfile lib/makepath lib/modechange lib/path-concat \
        lib/hash lib/filemode lib/same lib/yesno \
        lib/getugroups lib/getusershell lib/idcache lib/savedir lib/save-cwd \
        lib/euidaccess lib/diacrit lib/addext lib/xgetcwd"
    extra="-DHAVE_CONFIG_H=1 -std=gnu89"
    float=yes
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

# The flags of the SDK README's recipe, with the port's includes in front of
# the SDK's and the subdirectories of the release before them.
include_flags=
for dir in $subdirs; do
    include_flags="$include_flags -I$work/src/$srcdir/$dir"
done

compile()
{
    regs=-mgeneral-regs-only
    [ "$float" = yes ] && regs=
    # shellcheck disable=SC2086  # the lists of words are on purpose
    $COMPILER -Os -ffreestanding -nostdinc \
        -isystem "$sdk/include" -isystem "$compiler_include" \
        -march=x86-64 -mno-red-zone -fno-pic -fno-pie -fno-stack-protector \
        -fno-asynchronous-unwind-tables -fno-merge-constants \
        -ffunction-sections -fdata-sections $regs \
        -I"$work/src/$srcdir" $include_flags -I"$work/src/$srcdir/port" $extra \
        -c "$1" -o "$2"
}

echo "build: $($COMPILER --version 2>/dev/null | head -n 1)"
for source in $sources; do
    # A source of a subdirectory (`sed/compile`, `lib/regex`) keeps its place
    # in the name of the object, with a dash: one directory of objects holds
    # the image and the link names them all.
    object=$(echo "$source" | tr '/' '-')
    compile "$work/src/$srcdir/$source.c" "$work/obj/$object.o"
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
