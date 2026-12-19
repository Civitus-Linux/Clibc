#include "syscall.h"
#include <stddef.h>
#include <stddef.h>
#include <stdint.h>
#include <errno.h>

static char *heap_end;

void *malloc(size_t n)
{
    if (n == 0) n = 1;
    if (n > SIZE_MAX - 16) goto fail;
    n = (n + 15) & ~(size_t)15;
    if (!heap_end) heap_end = (char *)syscall3(12, 0, 0, 0);
    char *p = heap_end;
    if (n > UINTPTR_MAX - (uintptr_t)p) goto fail;
    char *want = p + n;
    char *got  = (char *)syscall3(12, (long)want, 0, 0);
    if (got < want) goto fail;
    heap_end = got;
    return p;

    fail:
        errno = ENOMEM;
        return 0;
}