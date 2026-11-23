# The licenses of `tar`

| Text | What it covers |
|---|---|
| `GPL-2.0` | GNU `tar` 1.13.25 itself, every source of `src/` and `lib/` that the image is built from: the upstream `COPYING`, byte for byte. The sources say "either version 2, or (at your option) any later version", which is `GPL-2.0-or-later` in the index. |
| `MIT-libmicroos_user` | `libmicroos_user.a` of the Micro OS SDK, linked into the image: the library of a program is MIT (the kernel's `LICENSE` of the release the SDK was cut from). |

The image carries both: the code of the release and the static library of this
system. The source offer of the GPL half is `sources/tar-1.13.25.tar.gz` and
`sources/tar-1.13.25.patch`, which rebuild it with `sh build.sh tar 1.13.25`.
