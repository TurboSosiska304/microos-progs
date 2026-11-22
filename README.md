# microos-progs

The repository of programs for [Micro OS](https://github.com/TurboSosiska304/Micro_OS):
a program per machine, and a signed index that `pkg` reads. This is the tree
where a program lives that is not the kernel — permissive or copyleft — and
the kernel tree stays what it is, MIT and portable code.

ADR 0024 (`docs/adr/0024-stream-and-installer.md` of the kernel) is the
decision this repository implements; `docs/wiki/pkg.md` is the user's side.

## Layout

```text
index.json                     the list: name, version, machine, abi, size, sha-256
index.json.sig                 the Ed25519 signature of index.json (64 raw bytes)
hello-1.0.0-x86_64.mox         a program
hello-1.0.0-x86_64.mox.sig     its signature (64 raw bytes)
microos-progs.pub              the key at the root, for `wget` on the machine
keys/microos-progs.pub         the same key, where a reader looks for it
meta/<program>.json            summary, license, source of a program (read by mkindex)
licenses/<program>/            the license texts a package carries
sources/                       the sources of the packages that must ship them
tools/mkindex.py               builds and signs index.json from the files here
```

`pkg` fetches `<base>/index.json.sig` and `<base>/index.json`, verifies the
signature against `/etc/pkg/keys/microos-progs.pub`, then fetches
`<base>/<file>` and `<base>/<file>.sig` for a program it installs. Everything
it reads is at the root of this repository, because the client joins the base
of the repository and the name of the file.

## The machine

```text
microos> wget https://turbososiska304.github.io/microos-progs/microos-progs.pub /etc/pkg/keys/microos-progs.pub
microos> pkg repo add https://turbososiska304.github.io/microos-progs/
:: repository microos-progs is https://turbososiska304.github.io/microos-progs/
microos> pkg sync
:: 1 package(s) in the index
microos> pkg install hello
:: download .../hello-1.0.0-x86_64.mox
:: signature ok
:: installed /usr/bin/hello
microos> exec hello
```

`pkg repo add` writes `<name> <url>` into `/etc/pkg.conf`; the key is the file
`/etc/pkg/keys/microos-progs.pub`, which is the copy of `microos-progs.pub` at
the root of this repository (`wget` brings it, and `keys/` keeps the same bytes
for a reader). A machine with no such file trusts the key of the image it
booted (ADR 0024 §3), and the image of `1.2` does not carry this key yet: the
copy above is the step until it does.

## Adding a program

1. Build it for the machine it names. `MOX1` is a flat image linked for the
   window of the port, so a program of `x86_64` is not a program of the board:
   a package names `machine` and `abi` (the version of the header of `MOX1`,
   `K_EXEC_VERSION`, 2 today).
2. Name the file `NAME-VERSION-MACHINE.mox` — `pkg` derives the default name
   from those three fields when `file` is absent.
3. Write `meta/NAME-VERSION-MACHINE.json` (see below), sign the program:

   ```bash
   microos_sign sign-file --key ~/.config/microos/keys/microos-progs.key \
       --in hello-1.0.0-x86_64.mox --sig hello-1.0.0-x86_64.mox.sig
   ```

4. `make index` — writes `index.json`, signs it, and `make check` proves that
   every digest and both signatures agree.

A program above `PKG_PACKAGE_MAX` (1 MiB, `components/pkg/include/pkg/pkg.h`)
does not install; the ceiling is what the client allocates in one block, and
`1.2` keeps it. `K_EXEC_MAX_IMAGE` (8 MiB) is the ceiling of the kernel, not
of the installer.

## `meta/<file>.json`

```json
{
  "summary": "says hello",
  "license": "MIT",
  "source": "https://github.com/TurboSosiska304/Micro_OS/blob/v1.1.2/ports/port_x86_64/programs/hello.c"
}
```

`summary` is at most 64 characters (`PKG_SUMMARY_MAX`). `license` is an SPDX
identifier or a list of them. `source` and `source_sha256` name the exact
source of the program — required for a copyleft package, see below. The
installer of `1.2` skips a field it does not know, so the index grows without
breaking an older machine.

## Licensing: why this tree exists

The kernel tree takes permissive code only (MIT, BSD-2-Clause, BSD-3-Clause,
ISC, Apache-2.0, zlib): `docs/licensing.md` of the kernel, rule 1. Copyleft
does not go into it — not into the kernel image, not into `third_party/`.

This repository is the other side of that boundary:

1. **A copyleft program runs as a program.** It is a separate file of `MOX1`,
   installed by the person who runs `pkg`, and linked into nothing of the
   kernel. That is what makes GPL-2.0, GPL-3.0 and LGPL programs possible at
   all on a machine whose kernel is MIT.
2. **A package carries its license.** `license` in the index, the texts under
   `licenses/<program>/`, and a copy in the release bundle.
3. **A copyleft package ships its source.** The exact tarball under
   `sources/`, the patches this port takes, `source` and `source_sha256` in
   `meta/`. Not a link to a page that may move: the bytes the package was
   built from.
4. **An LGPL library is statically linked, so it stays relinkable.** There is
   no dynamic linker in the system: a package that links an LGPL library ships
   the object files and the link command under `sources/`, which is the way the
   LGPL lets a static link stand.

A package that breaks 2–4 is refused by `make check` once the index carries
`license`/`source` (the fields are read by this repository now and by `pkg`
from `1.3`). `docs/adr/0025-copyleft-outside-the-tree.md` of the kernel is the
decision; this file is its practice.

## The key

The private key never enters this repository: it lives outside the tree, in
`~/.config/microos/keys/microos-progs.key` on the machine that cuts a release.
The public half is `keys/microos-progs.pub`, thirty-two bytes as hexadecimal,
the same text `microos_sign pubkey` writes.

A key is rotated by publishing a new `keys/microos-progs.pub` in a commit of
its own, before the first index signed with the new private key, and by
announcing both in the release notes of the kernel. A machine verifies what it
has; an index signed with a key it does not know does not install.

## The checks

```bash
make check        # every digest, both signatures, the names and the limits
make index        # rebuild and sign index.json
make serve        # http://127.0.0.1:8000/ for a guest (10.0.2.2:8000)
```

The empty index is valid: a repository with no package is a repository that
answers `0 package(s) in the index`, not an error.

## What is not here yet

* The SDK: the programs of this repository are built against the headers,
  `libc` and linker script of the kernel tree, which `1.3` publishes as a
  sysroot (`make sdk`). Until then a package is built from a checkout of
  `Micro_OS` by hand.
* A CI that builds, signs and publishes on a tag. Until then `make index` on
  the release machine is the publisher.
* `license` and `source` in the index as fields `pkg` enforces; today they are
  metadata of this repository and are checked by `make check`.
