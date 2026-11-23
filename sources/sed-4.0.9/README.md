# The sources of sed 4.0.9

`sources/sed-4.0.9.tar.gz` is the release as GNU published it, byte for byte:
752 KiB, sha-256 `c365874794187f8444e5d22998cd5888ffa47f36def4b77517a808dec27c0600`.
`sources/sed-4.0.9.patch` is every change the port takes, in order, with the
reason of each hunk in its header. `sources/sed-4.0.9/BUILD` is the command
that produced the image, and `src/sed/` is the same two together with the
`port/` layer the build copies in.

The digest above is the one `source_sha256` of `meta/sed-4.0.9-x86_64.mox.json`
names; `make check` verifies it against this tarball, so the source offer of
the package is a file of this repository and not a URL that may move.

Upstream: <https://ftp.gnu.org/gnu/sed/sed-4.0.9.tar.gz>
(GNU sed 4.0.9, 2004; GPL-2.0-or-later, with the regex, getopt and obstack of
the release under LGPL-2.1-or-later, see `licenses/sed/`).
