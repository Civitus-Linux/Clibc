#include "syscall.h"

long write(int fd, const void *buf, unsigned long n) {
    return syscall3(1, fd, (long)buf, n);
}
long read(int fd, void *buf, unsigned long n) {
    return syscall3(0, fd, (long)buf, n);
}
void _exit(int code) {
    syscall3(60, code, 0, 0);
    for (;;);
}