/*
 * Micro OS port of fileutils dd (4.1): stubs for missing libc/lib bits.
 */
#include <config.h>
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

size_t __fpending(FILE *fp)
{
    (void)fp;
    return 0;
}

int strerror_r(int errnum, char *buf, size_t buflen)
{
    const char *msg = strerror(errnum);
    size_t n;
    if (buf == NULL || buflen == 0) {
        return ERANGE;
    }
    n = strlen(msg);
    if (n >= buflen) {
        memcpy(buf, msg, buflen - 1);
        buf[buflen - 1] = '\0';
        return ERANGE;
    }
    memcpy(buf, msg, n + 1);
    return 0;
}

void *memrchr(const void *s, int c, size_t n)
{
    const unsigned char *p = (const unsigned char *)s + n;
    while (n-- > 0) {
        --p;
        if (*p == (unsigned char)c) {
            return (void *)p;
        }
    }
    return NULL;
}

#include <stdint.h>
#include <sys/types.h>
uintmax_t strtoumax(const char *text, char **end, int base)
{
    return (uintmax_t)strtoull(text, end, base);
}

int getpagesize(void)
{
    return 4096;
}

char *getwd(char *buf)
{
    if (buf == NULL) { errno = EINVAL; return NULL; }
    return getcwd(buf, 4096);
}

