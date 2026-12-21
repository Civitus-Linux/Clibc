#ifndef _STDDEF_H
#define _STDDEF_H

#include <Clibc_Configuration.h>

#ifdef __CLIBC_IS_X86_64__
    typedef unsigned long size_t;
    typedef long ptrdiff_t;
#else
    #error "stddef.h: unsupported linux architecture"
#endif

#ifdef __cplusplus
    #define NULL 0
#else
    #define NULL ((void*)0)
#endif

typedef struct {
    long long __ll;
    long double __ld;
} max_align_t;

#define offsetof(t, m) __builtin_offsetof(t, m)

#endif
