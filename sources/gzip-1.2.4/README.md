# The sources of gzip 1.2.4

`sources/gzip-1.2.4.tar.gz` is the release as GNU published it, byte for byte:
216 KiB, sha-256
`1ca41818a23c9c59ef1d5e1d00c0d5eaa2285d931c0fb059637d7c0cc02ad967`.
`sources/gzip-1.2.4.patch` is every change the port takes, with the reason of
each hunk in its header: one hunk in the getopt the release carries. The
answers of `configure` are not a hunk at all - this release has no `config.h`
and keeps them in DEFS, so the port puts them in `src/gzip/port/config.h` and
forces the file into every source. `sources/gzip-1.2.4/BUILD` is the command
that produced the image, and `src/gzip/` is the same two together with the
`port/` layer.

The digest above is the one `source_sha256` of `meta/gzip-1.2.4-x86_64.mox.json`
names; `make check` verifies it against this tarball, so the source offer of
the package is a file of this repository and not a URL that may move.

Upstream: <https://ftp.gnu.org/gnu/gzip/gzip-1.2.4.tar.gz>
(GNU gzip 1.2.4, 1993; GPL-2.0-or-later, see `licenses/gzip/`).

## Why this release

1.2.4 is the first release of the line that compresses and decompresses with
the code of today: `deflate.c`, `inflate.c` and `trees.c` are the sources zlib
grew out of, the release has no gnulib, and its `configure` of 1993 keeps every
answer in DEFS instead of a generated `config.h`. Its only dependency beyond
the calls of this system is a `getopt_long` of its own, which it carries. The
next tarball, 1.2.4a, is not another version of the code: it differs from this
one in five documentation files and nothing else (the bug address of the
README, the manual and the algorithm notes), so the package stays 1.2.4.

## The one call the ABI does not have

Nothing of the compressor is ported: the CRC, the trees, the deflate and the
inflate are the release's own code. The two calls it wants that this library
lacks are `utime` (the moment of a file) and `chown` (its owner), and the
release has a define for a host without each of them, which
`src/gzip/port/config.h` takes: `NO_UTIME` and `NO_CHOWN`. The C file of a
port layer would be two stubs that say `ENOSYS` beside every file; the
release's own path says nothing and does the honest thing, which is to leave
the moment and the owner to the filesystem.

