#ifndef _ERRNO_H
#define _ERRNO_H

#include <Clibc_Configuration.h>

extern int errno;

#define EPERM   1
#define ENOENT  2
#define EINTR   4
#define EIO     5
#define EBADF   9
#define EAGAIN 11
#define ENOMEM 12
#define EACCES 13
#define EFAULT 14
#define EINVAL 22

#endif
