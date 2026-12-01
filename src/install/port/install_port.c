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

struct utimbuf;
int utime(const char *path, const struct utimbuf *times){(void)path;(void)times; if(times==0) return 0; errno=ENOSYS; return -1;}

#include <sys/stat.h>
#include <unistd.h>
#include <stdarg.h>
int rpmatch(const char *response){return (response && (*response=='y'||*response=='Y'))?1:0;}
int link(const char *from,const char *to){(void)from;(void)to;errno=ENOSYS;return -1;}
int mknod(const char *path, mode_t mode, dev_t dev){(void)path;(void)mode;(void)dev;errno=ENOSYS;return -1;}
int chown(const char *path, uid_t owner, gid_t group){(void)path;(void)owner;(void)group;return 0;}
int isdir(const char *path){struct stat st; return stat(path,&st)==0 && S_ISDIR(st.st_mode);}
int execlp(const char *file, const char *arg, ...){
    /* minimal: not supported; install --strip may call this */
    (void)file;(void)arg; errno=ENOSYS; return -1;
}

gid_t getegid(void){return 0;}

char *getwd(char *buf){ if(!buf){errno=EINVAL;return NULL;} return getcwd(buf,4096); }
