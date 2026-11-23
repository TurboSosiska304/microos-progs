/*
 * Micro OS — `<alloca.h>`, which the compiler of this build carries as a
 * builtin. The release includes the header from the generated parser
 * (lib/getdate.c) on a system that has it, and this one has the call.
 */
#ifndef MICRO_OS_ALLOCA_H
#define MICRO_OS_ALLOCA_H

#define alloca(size) __builtin_alloca(size)

#endif /* MICRO_OS_ALLOCA_H */
