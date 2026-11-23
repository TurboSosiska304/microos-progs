# The licenses of `sed`

| Text | What it covers |
|---|---|
| `GPL-2.0` | GNU `sed` 4.0.9 itself (`sed/*.c`, `lib/utils.c`, `lib/getopt*.c`): the upstream `COPYING`, byte for byte. The sources say "either version 2, or (at your option) any later version", which is `GPL-2.0-or-later` in the index. |
| `LGPL-2.1` | The matcher and the two helpers the release copies from the GNU C library: `lib/regex.c` (LGPL 2.1 or later), `lib/obstack.c` and `lib/strverscmp.c` (the "Library General Public License, version 2 or later"). The last two are taken under 2.1 by the clause that allows a later version, so the image as a whole is `LGPL-2.1-or-later` and the index says so. |
| `MIT-libmicroos_user` | `libmicroos_user.a` of the Micro OS SDK, linked into the image: the library of a program is MIT (the kernel's `LICENSE` of the release the SDK was cut from). |

The image carries all three: the code of the release, the two parts of the C
library it copies, and the static library of this system. The source offer of
the copyleft half is `sources/sed-4.0.9.tar.gz` and
`sources/sed-4.0.9.patch`, which rebuild it with `sh build.sh sed 4.0.9`.

The texts of `lib/obstack.c` and `lib/strverscmp.c` name the license as the
GNU Library General Public License version 2; `LGPL-2.1` is the same license
with the later version taken, and the file is here for both.
