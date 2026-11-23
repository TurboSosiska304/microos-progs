# The sources of diff 2.8.1

`sources/diff-2.8.1.tar.gz` is GNU diffutils 2.8.1 as GNU published it, byte
for byte: 762 KiB, sha-256
`c5001748b069224dd98bf1bb9ee877321c7de8b332c8aad5af3e2a7372d23f5a`. The file
of `pkg` is named for the program it carries (`diff`), so the tarball is named
that way too; inside, the directory is the upstream one, `diffutils-2.8.1/`.
`sources/diff-2.8.1.patch` is every change the port takes, with the reason of
each hunk in its header: one hunk of the release and the two headers a
`configure` run would have written. `sources/diff-2.8.1/BUILD` is the command
that produced the image, and `src/diff/` is the same two together with the
`port/` layer the build copies in.

The digest above is the one `source_sha256` of `meta/diff-2.8.1-x86_64.mox.json`
names; `make check` verifies it against this tarball, so the source offer of
the package is a file of this repository and not a URL that may move.

Upstream: <https://ftp.gnu.org/gnu/diffutils/diffutils-2.8.1.tar.gz>
(GNU diffutils 2.8.1, 2002; GPL-2.0-or-later, see `licenses/diff/`).

## Why this release

2.8.1 is the last release of the line before diffutils moved to gnulib, which
is the same reason `patch` is 2.5.4: the releases after it carry a `lib/`
whose headers are written by a `configure` run that compiles and runs a test
program against the library of the build host. The 2.8.1 tree has its own
`lib/` of fifteen small files, a `config.h` a person writes by hand
(`src/diff/port/config.h`), and no dependency beyond the calls this system
has.
