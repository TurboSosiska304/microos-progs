/*
 * Micro OS port of fileutils sync (4.1): minimal stubs for the lib layer.
 */
#include <config.h>
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdarg.h>
#include <string.h>

#include "closeout.h"
#include "error.h"
#include "long-options.h"

extern char *program_name;

void close_stdout_set_status(int status) { (void)status; }
void close_stdout_set_file_name(const char *file) { (void)file; }
void close_stdout(void)
{
    if (fclose(stdout) != 0) {
        error(1, errno, "write error");
    }
}
void close_stdout_status(int status)
{
    if (fclose(stdout) != 0) {
        error(status, errno, "write error");
    }
}

void (*error_print_progname)(void) = 0;

void error(int status, int errnum, const char *format, ...)
{
    va_list ap;
    fflush(stdout);
    fprintf(stderr, "%s: ", program_name ? program_name : "sync");
    va_start(ap, format);
    vfprintf(stderr, format, ap);
    va_end(ap);
    if (errnum) {
        fprintf(stderr, ": %s", strerror(errnum));
    }
    fputc('\n', stderr);
    if (status) {
        exit(status);
    }
}

void error_at_line(int status, int errnum, const char *fname,
                   unsigned int lineno, const char *format, ...)
{
    va_list ap;
    fflush(stdout);
    fprintf(stderr, "%s:%s:%u: ", program_name ? program_name : "sync",
            fname ? fname : "", lineno);
    va_start(ap, format);
    vfprintf(stderr, format, ap);
    va_end(ap);
    if (errnum) {
        fprintf(stderr, ": %s", strerror(errnum));
    }
    fputc('\n', stderr);
    if (status) {
        exit(status);
    }
}

void parse_long_options(int argc, char **argv, const char *command_name,
                        const char *package, const char *version,
                        const char *authors, void (*usage_fn)(int))
{
    int i;
    (void)command_name; (void)package; (void)authors;
    for (i = 1; i < argc; i++) {
        if (strcmp(argv[i], "--help") == 0) {
            usage_fn(0);
        } else if (strcmp(argv[i], "--version") == 0) {
            printf("%s (%s) %s\n", command_name ? command_name : "sync",
                   package ? package : PACKAGE, version ? version : VERSION);
            exit(0);
        }
    }
}

/* Micro OS has no global sync(2) in the user ABI; the filesystem writes
 * through the block layer it owns, so a no-op is the honest answer. */
void sync(void) {}

