#include <syscall.h>
#include <stddef.h>

static char *heap_end;

void *malloc(size_t n) {
    n = (n + 15) & ~15UL;
    if (!heap_end) heap_end = (char*)syscall3(12, 0, 0, 0);
    char *p = heap_end;
    char *new_end = (char*)syscall3(12, (long)(p + n), 0, 0);
    if (new_end < p + n) return 0;
    heap_end = new_end;
    return p;
}
void free(void *p) { (void)p; }