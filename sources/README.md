# The sources of the packages

A permissive package needs its source for a reason of good practice: a reader
should be able to rebuild what the machine runs. A copyleft package needs it
as a condition of the license, and it is the reason this directory exists.

## What a copyleft package puts here

```text
src/NAME/                        the upstream tree with the port applied, and port/
sources/NAME-VERSION.tar.gz      the exact bytes of the release
sources/NAME-VERSION.patch       every change this port takes, in order
sources/NAME-VERSION/BUILD       the command that produced the package
```

The tree of `src/NAME/` is the tarball with the patch applied: it is the tree a
reader browses, and `build.sh` never reads it except for `port/` - the bytes
of the build are the tarball and the patch, so a drift between the two shows
up as a build that does not apply.

Three rules:

1. **The bytes, not a link.** `source` in `meta/` may point at a page for a
   reader, but `source_sha256` is checked against the tarball here, and the
   tarball is what the package was built from.
2. **The patches are the port.** A change to an upstream file is in the patch
   file with a line saying why; the tarball is upstream plus that patch, so a
   rebuild of the release is possible years later.
3. **A static LGPL link stays relinkable.** The package ships the object files
   it was linked from and the link command (`BUILD`). The user can relink it
   against a modified library, which is what LGPL §6 asks for on a system with
   no dynamic linker.

## What a permissive package puts here

At least `sources/NAME-VERSION/BUILD` and the URL under `source`. The tarball is
optional when the upstream release is immutable and the URL names the exact
version; a repository that publishes a tarball for every package is preferred,
because a URL can disappear and a package that cannot be rebuilt is a package
nobody can trust.

## Where the license texts live

`licenses/NAME/` holds every license a package carries — its own and those of
the libraries linked into it — and `license` in `meta/` lists the SPDX
identifiers. A binary carries the licenses of what it contains.
