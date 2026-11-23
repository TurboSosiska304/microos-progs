# tar 1.13.25 on Micro OS

The vendored upstream tree of GNU `tar` 1.13.25, with the hunks of the port
applied (`sources/tar-1.13.25.patch`) and the layer of `port/` beside them. The
exact bytes it was taken from are `sources/tar-1.13.25.tar.gz`.

## Why this release

1.13.25 is the last release of the 1.13 branch and the last before the sources
moved to gnulib: `lib/` is inside the tarball, `getdate.c` is already generated
from `getdate.y`, and a `config.h` can be written by hand. It proves what the
milestone asks of an archiver: a header of 512 bytes written and read back, a
tree of names and modes, and the calls of a filesystem the ABI has
(`open`, `read`, `write`, `mkdir`, `chmod`, `utimes` when the system has it).

It is also the first package of this repository that computes in floating
point: `lib/human.c` prints a size as `1.4k` with a `double`, and `hash.c`
prints the load of its table as a percentage. The port is built without
`-mgeneral-regs-only`, which the machine allows (see
`sources/tar-1.13.25/BUILD`).

## What is ours

| File | What |
|---|---|
| `port/config.h` | the answers of `configure`, written by hand |
| `port/tar_port.c` | the calls the library does not carry: `utime`, `mknod`, `creat`, `dup`, `kill`, `geteuid`, `getgid`, `getegid`, `setuid`, `setgid`, `chown`, `link`, `system`, `execl`, `execlp`, `strtoimax`, `strtoumax` |
| `port/utime.h` | `<utime.h>`, which the library of a program does not carry |
| `port/alloca.h` | `<alloca.h>`, which the compiler carries as a builtin |
| `port/localedir.h` | the header the Makefile of the release generates for the directory of the catalogs |
| `lib/fnmatch.h` | the file `configure` links to `lib/fnmatch.hin`, added by the patch |
| `lib/getline.h` | one hunk: `<stdio.h>` of this system declares `getline` with `ssize_t` |
| `src/buffer.c` | one hunk: the volume number is read with `fgets`/`sscanf`, the library having no `fscanf` |

Everything else is the release, byte for byte, with the three hunks named in
`sources/tar-1.13.25.patch`. The sources are not edited anywhere else: the next
release of the port updates the tarball and the patch.

## The moments of a file

The machine has one clock, the uptime of the boot, and the filesystem stamps a
record with the moment it was written; the ABI has no call to set that moment
(`utimes` answers `ENOSYS`, `docs/porting-programs.md`). `port/tar_port.c`
therefore answers the request of a member's time with the moment the file
already has instead of an error: the extraction of an archive is the files it
writes, and a moment of another machine is not a file that failed. `tar xmf`
leaves the moment alone on purpose, and `tar tvf` of an archive made here
shows the uptime of the machine at the moment of the write.

The release asks `fstat` twice for something a descriptor cannot answer here
(`components/libc/user/src/stat.c`: the size and not the mode or the moments),
and the patch names both calls: `sed -i`'s mode is the `stat` of the name, and
the "file changed as we read it" of `create.c` is a `stat` of the member.

## What does not work

`-z`, `-j`, `--use-compress-program`: the release starts the compressor with
`fork` and `execlp`, and the machine has no `/bin/gzip` to start. The fork of
a program is real on this port (ADR 0005), but the exec of a name that is not
there leaves two copies of the child path of tar running, and the machine
reports `the program did not end`; the archive is not written. This is a debt
of the fork path of the library, not of the package (`docs/debts.md` of the
kernel tree), and a gzip package would not by itself make `tar czf` work.

`--rsh-command`, `--files-from` from a remote host, and the `-F`/`--info-script`
of a multi-volume archive: the first needs `rsh`, which the machine does not
have, and the second needs a shell (`system`), which it does not have either.

A FIFO and a hard link of an archive are reported as not extractable: the VFS
has no device nodes and no links. A symbolic link is reported the same way; an
owner is set (`-p`) with the one owner of the VFS and no group, which is the
shape of a record of this system.

## The build

`sh build.sh tar 1.13.25` at the root of the repository, with the SDK of Micro
OS (`make sdk` of the kernel tree). The command and its flags are in
`sources/tar-1.13.25/BUILD`.
