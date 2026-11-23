/*
 * Micro OS — `<utime.h>` for patch 2.5.4.
 *
 * The library of a program has no `<utime.h>`: a record of MicroFS, ext2 or
 * FAT32 carries the moments the filesystem wrote and there is no call to set
 * them (the ABI answers ENOSYS for `utimes`, and `docs/porting-programs.md`
 * names it as the shape of this system). The structure is still the one the
 * source expects, and `utime` is a function of the port so that patch has
 * something to call and can report that the machine did not set the time.
 */
#ifndef MICRO_OS_PATCH_UTIME_H
#define MICRO_OS_PATCH_UTIME_H

#include <time.h>

struct utimbuf {
    time_t actime;
    time_t modtime;
};

int utime(const char *path, const struct utimbuf *times);

#endif /* MICRO_OS_PATCH_UTIME_H */
