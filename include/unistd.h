#ifndef _UNISTD_H
#define _UNISTD_H

#include <stddef.h>
#include <Clibc_Configuration.h>

typedef long ssize_t;

#define STDIN_FILENO  0
#define STDOUT_FILENO 1
#define STDERR_FILENO 2

ssize_t read(int fd, void *buf, size_t n);
ssize_t write(int fd, const void *buf, size_t n);
void _exit(int status) __attribute__((noreturn));

#endif
