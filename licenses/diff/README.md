# The licenses of `diff`

| Text | What it covers |
|---|---|
| `GPL-2.0` | GNU diffutils 2.8.1 itself: the upstream `COPYING`, byte for byte. The sources say "either version 2, or (at your option) any later version", which is `GPL-2.0-or-later` in the index. |
| `MIT-libmicroos_user` | `libmicroos_user.a` of the Micro OS SDK, linked into the image: the library of a program is MIT (the kernel's `LICENSE` of the release the SDK was cut from). |

The image carries both: the code of the release and the static library of this
system. The source offer of the GPL half is `sources/diff-2.8.1.tar.gz` and
`sources/diff-2.8.1.patch`, which rebuild it with `sh build.sh diff 2.8.1`.

Three files of the release beside its own COPYING keep the older GNU Library
General Public License, version 2, in their headers: `lib/posixver.c`,
`lib/strftime.c` and `lib/gettext.h` (the first two are compiled, the third is
the header the release uses for its messages). The GNU project's intent in
that generation of files was the LGPL of the C library, and the whole of
diffutils 2.8.1 is distributed under GPL-2.0-or-later; the package names the
stricter of the two and ships `COPYING` as the release does. The library of
this system is MIT, so nothing of the image is LGPL.
