#include <config.h>
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <sys/types.h>
#include <sys/time.h>
size_t __fpending(FILE *fp){(void)fp;return 0;}
int strerror_r(int errnum,char *buf,size_t buflen){const char*m=strerror(errnum);size_t n=strlen(m);if(!buf||!buflen)return ERANGE;if(n>=buflen){memcpy(buf,m,buflen-1);buf[buflen-1]=0;return ERANGE;}memcpy(buf,m,n+1);return 0;}
void *memrchr(const void *s,int c,size_t n){const unsigned char *p=(const unsigned char*)s+n;while(n-->0){--p;if(*p==(unsigned char)c)return (void*)p;}return NULL;}
uintmax_t strtoumax(const char*t,char**e,int b){return (uintmax_t)strtoull(t,e,b);}
int getpagesize(void){return 4096;}
/* utime is not in the user ABI; Micro OS owns file times. Return 0 for NULL
 * (touch of now) as best effort, ENOSYS otherwise. */
int utime(const char *path, const struct utimbuf *times){
    (void)path; (void)times;
    if (times == NULL) return 0;
    errno = ENOSYS; return -1;
}
