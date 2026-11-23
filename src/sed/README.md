# sed 4.0.9 on Micro OS

The vendored upstream tree of GNU `sed` 4.0.9, with the hunks of the port
applied (`sources/sed-4.0.9.patch`) and the layer of `port/` beside them. The
exact bytes it was taken from are `sources/sed-4.0.9.tar.gz`.

## Why this release

`sources/README.md` of this repository and `docs/porting-gpl.md` of the kernel
tree say why the first packages are the releases before gnulib: a `configure`
script cannot run for this machine, and the generated headers of gnulib are a
product of that run. `sed` 4.0.9 is the last of 4.0.x and the first release of
its branch with the matcher of glibc as a copy of its own (`lib/regex.c`),
which is the thing this port proves: a regular expression compiled and
matched by the program, not by a library it does not have.

It also needs no `fork` and no `system`: the `e` command of a script is
`popen`, which this library answers with `ENOSYS`; every other mode is the
release as it was written.

## What is ours

| File | What |
|---|---|
| `port/config.h` | the answers of `configure`, written by hand |
| `port/sed_port.c` | `mkstemp`, which the library of a program does not carry, with the `access` check the ABI's missing `O_EXCL` needs |
| `lib/regex.h` | the file `configure` links to `lib/regex_.h`, added by the patch |
| `sed/execute.c` | one hunk: the mode of a file edited in place is the `stat` of its name and the `chmod` of the name of the temporary file, the library's `fstat` knowing the size and not the mode and the ABI having no `fchmod` |

Everything else is the release, byte for byte, with the two hunks named in
`sources/sed-4.0.9.patch`. The sources are not edited anywhere else: the next
release of the port updates the tarball and the patch.

## What does not work

The `e` command of a script and the `e` flag of a substitution start a shell
with `popen`, which this library answers with `ENOSYS`: there is no `/bin/sh`
under a program and no pipe of a shell. The command reports the failure; every
other command of the language is the release.

`-E` does not exist in 4.0.9: the extended syntax is `-r` (`--regexp-extended`),
as the `--help` of the image says. `-i.bak` is the syntax of a later release;
here the suffix is `-iSUFFIX`, and the backup is written beside the file.

## The build

`sh build.sh sed 4.0.9` at the root of the repository, with the SDK of Micro OS
(`make sdk` of the kernel tree). The command and its flags are in
`sources/sed-4.0.9/BUILD`.
