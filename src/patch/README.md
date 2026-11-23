# patch 2.5.4 on Micro OS

The vendored upstream tree of GNU `patch` 2.5.4, with the two hunks of the
port applied (`sources/patch-2.5.4.patch`) and the layer of `port/` beside
them. The exact bytes it was taken from are `sources/patch-2.5.4.tar.gz`.

## Why this release

The five programs of the milestone are all built with autotools, and a
`configure` script cannot run for this machine: it links and runs a test
program with the library of the build host, and the program here has neither
the host's library nor a process to run in. The releases of `diffutils`,
`patch`, `sed` and `gzip` of today also vendor gnulib, whose generated
headers are a product of that `configure` run. `make` has no gnulib, but it
is a program of `fork`, `execve` and a pipe, and this ABI has no pipe from a
program and no `fork` of a program from the shell.

`patch` 2.5.4 is the release before the move to gnulib: fifteen sources, a
`config.h` any person can write by hand, and the calls of a Unix-like system
this machine already has. It is the smallest of the five that builds here, and
it proves what the plan asks of it: a file written from a diff, its mode and
its replacement (`rename`).

## What is ours

| File | What |
|---|---|
| `port/config.h` | the answers of `configure`, written by hand |
| `port/patch_port.c` | the calls the ABI does not have (`utime`, `system`, `mktemp`, `creat`, `kill`, `geteuid`, `setbuf`) and `rename` with a relative name, which the kernel of 1.4.0-rc1 answers EINVAL |
| `port/utime.h` | `<utime.h>`, which the library of a program does not carry |

Everything else is the release, byte for byte, with the two hunks named in
`sources/patch-2.5.4.patch`. The sources are not edited anywhere else: the
next release of the port updates the tarball and the patch.

## The build

`sh build.sh patch 2.5.4` at the root of the repository, with the SDK of
Micro OS (`make sdk` of the kernel tree). The command is in
`sources/patch-2.5.4/BUILD`.
