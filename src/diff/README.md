# diff 2.8.1 on Micro OS

The vendored upstream tree of GNU diffutils 2.8.1, with the hunk of the port
applied (`sources/diff-2.8.1.patch`) and the layer of `port/` beside it. The
exact bytes it was taken from are `sources/diff-2.8.1.tar.gz`.

## Why this release

The five programs of the milestone are built without a `configure` run: that
script links and runs a test program with the library of the build host, and a
program here has neither the host's library nor a process to run in. The
releases of today also vendor gnulib, whose generated headers are a product of
that run. 2.8.1 is the last of the line before the move: a `lib/` of small
files of its own, a `config.h` any person can write by hand, and the calls of
a Unix-like system this machine has.

`diff` is the second of the five after `patch`, and it proves a different
thing: a program that reads two files, compares them line by line, and exits
with a status the shell can branch on. The GNU regular expressions of the
release (`-I`) and its `fnmatch` (`-x`) are the two pieces of `lib/` the
build compiles from the release instead of taking from the library of this
system, because this system's are narrower.

## What is ours

| File | What |
|---|---|
| `port/config.h` | the answers of `configure`, written by hand |
| `port/diff_port.c` | the two calls the ABI does not have: `kill` of another task, `strtoumax` |
| `lib/regex.h`, `lib/fnmatch.h` | the two headers `configure` would have written (in the patch) |

Everything else is the release, byte for byte, with the one hunk named in
`sources/diff-2.8.1.patch` (`src/system.h` includes `<sys/time.h>` for the
`struct timeval` of `gettimeofday`). The sources are not edited anywhere else:
the next release of the port updates the tarball and the patch.

## What it does not do

`diff -l` paginates through `pr` with a child process of its own. ADR 0005
gives `fork` a task with a copy of the address space and there is no `vfork`,
so the release takes its `popen` path, and `popen` of this library answers
ENOSYS: the mode reports that it could not start the program. `pr` is not on
the machine in any case.

## The build

`sh build.sh diff 2.8.1` at the root of the repository, with the SDK of Micro
OS (`make sdk` of the kernel tree). The command is in
`sources/diff-2.8.1/BUILD`.
