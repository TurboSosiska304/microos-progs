# gzip 1.2.4 on Micro OS

The vendored upstream tree of GNU gzip 1.2.4, with the hunk of the port
applied (`sources/gzip-1.2.4.patch`) and the layer of `port/` beside it. The
exact bytes it was taken from are `sources/gzip-1.2.4.tar.gz`.

## Why this release

1.2.4 is from 1993 and has no `configure` of the generation that generates a
`config.h` by running a program: its answers are DEFS on the command line of
its Makefile, which the port keeps in `port/config.h`. It is the release whose
`deflate.c`, `inflate.c` and `trees.c` zlib was extracted from, so the whole
compressor is the release's own code and nothing of it is a port.

## What is ours

| File | What |
|---|---|
| `port/config.h` | the answers of `configure`, forced into every source by the build |

There is no C file of the port. The two calls this system lacks are the two
the release has a define for, and the port takes them: `NO_UTIME` (nothing can
set the moment of a file here) and `NO_CHOWN` (the machine has one owner and
the ABI has no `chown`). Neither prints anything: `gzip file` compresses
quietly, the moment of the original still travels in the header, and the
owner of the result is the one user.

Everything else is the release, byte for byte, with the one hunk named in
`sources/gzip-1.2.4.patch`: the `strncmp` declaration of its own `getopt.c`,
which counts a size in `int` for a 16-bit host. The `O_EXCL` the release names
is a define of zero in `port/config.h` - the kernel has no exclusive create -
with the release's own `check_ofname` still refusing a name that is taken.

## What it does not do

`gzip -N` cannot give the decompressed file the moment of the original: the
filesystem of this machine writes the moment of a record and the ABI has no
`utime`, so the release's `NO_UTIME` path is the one it takes, without a
message. The moment is still in the header and `gzip -l -v` prints it.

The scripts of the release (gunzip, zcat, zgrep, zless, znew) are a shell and a
pipe between programs; this system has neither for a program, so the package
is the command. The assembler `match.S` of the release is not compiled: the C
deflate is the portable path.

## The build

`sh build.sh gzip 1.2.4` at the root of the repository, with the SDK of Micro
OS (`make sdk` of the kernel tree). The command is in
`sources/gzip-1.2.4/BUILD`.
