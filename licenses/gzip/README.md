# The licenses of `gzip`

| Text | What it covers |
|---|---|
| `GPL-2.0` | GNU gzip 1.2.4 itself: the upstream `COPYING`, byte for byte. The sources say "either version 2, or (at your option) any later version", which is `GPL-2.0-or-later` in the index. |
| `MIT-libmicroos_user` | `libmicroos_user.a` of the Micro OS SDK, linked into the image: the library of a program is MIT (the kernel's `LICENSE` of the release the SDK was cut from). |

The image carries both: the code of the release and the static library of this
system. The source offer of the GPL half is `sources/gzip-1.2.4.tar.gz` and
`sources/gzip-1.2.4.patch`, which rebuild it with `sh build.sh gzip 1.2.4`.

Two pieces of the release are not the GPL of its COPYING, and the sources say
so in their own headers: the decompression code (`unzip.c`, `inflate.c`) was
written and put in the public domain by Mark Adler, and the parts of `lzw.c`
and `unlzw.c` are derived from the public domain `compress` of Spencer Thomas
and others. They travel inside a GPL-2.0-or-later program, which is what the
package names; the notices are in the files.
