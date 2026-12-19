#include <syscall.h>
#include <unistd.h>

long read(int fd, void *buf, unsigned long n)
{
    return __syscall_ret(syscall3(0, fd, (long)buf, n));
}