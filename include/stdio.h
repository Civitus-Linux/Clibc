#ifndef _STDIO_H
#define _STDIO_H

#include <Clibc_Configuration.h>
#include <stddef.h>

#define EOF (-1)

typedef
struct {
    int fd;
    int eof;
    int error;
} FILE;

extern FILE *stdin;
extern FILE *stdout;
extern FILE *stderr;

#define stdin stdin
#define stdout stdout
#define stderr stderr

#endif /* _STDIO_H */
