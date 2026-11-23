# The sources of patch 2.5.4

`sources/patch-2.5.4.tar.gz` is the release as GNU published it, byte for
byte: 184 KiB, sha-256 `dd2fc5a745bfca5450d13d7032fdc47ab102514aae3efb3fe334a6eff87df799`.
`sources/patch-2.5.4.patch` is every change the port takes, in order, with the
reason of each hunk in its header. `sources/patch-2.5.4/BUILD` is the command
that produced the image, and `src/patch/` is the same two together with the
`port/` layer the build copies in.

The digest above is the one `source_sha256` of `meta/patch-2.5.4-x86_64.mox.json`
names; `make check` verifies it against this tarball, so the source offer of
the package is a file of this repository and not a URL that may move.

Upstream: <https://ftp.gnu.org/gnu/patch/patch-2.5.4.tar.gz>
(GNU patch 2.5.4, 1999; GPL-2.0-or-later, see `licenses/patch/`).
