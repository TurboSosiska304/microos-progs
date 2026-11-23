# The sources of tar 1.13.25

`sources/tar-1.13.25.tar.gz` is the release as GNU published it, byte for
byte: 1281 KiB, sha-256
`a89add470f811ede0bf1b004ab9dff16dd370fd039b6ded4bdb788681efa8593`.
`sources/tar-1.13.25.patch` is every change the port takes, in order, with the
reason of each hunk in its header. `sources/tar-1.13.25/BUILD` is the command
that produced the image, and `src/tar/` is the same two together with the
`port/` layer the build copies in.

The digest above is the one `source_sha256` of
`meta/tar-1.13.25-x86_64.mox.json` names; `make check` verifies it against
this tarball, so the source offer of the package is a file of this repository
and not a URL that may move.

Upstream: <https://alpha.gnu.org/gnu/tar/tar-1.13.25.tar.gz>
(GNU tar 1.13.25, 2001; GPL-2.0-or-later, see `licenses/tar/`). The release is
no longer on `ftp.gnu.org`, which carries only `tar-1.13` of that branch; the
archive of `alpha.gnu.org` is where the 1.13.x releases of 2000 and 2001 live.
