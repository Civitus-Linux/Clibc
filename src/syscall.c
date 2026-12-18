#include <errno.h>
int errno;

long __syscall_ret(unsigned long r)
{
    if (r >= (unsigned long)-4095) {
        errno = -(long)r;
        return -1;
    }
    return (long)r;
}