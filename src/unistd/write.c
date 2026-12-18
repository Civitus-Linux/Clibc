#include <syscall.h>
long write(int fd, const void *buf, unsigned long n)
{
    return __syscall_ret(syscall3(1, fd, (long)buf, n));
}