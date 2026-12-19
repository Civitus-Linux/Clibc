#include <syscall.h>
#include <unistd.h>

void _exit(int code)
{
    __syscall_ret(syscall3(60, code, 0, 0));
    for (;;);
}