#include <stdio.h>

static FILE _stdin  = { .fd = 0, .eof = 0, .error = 0 };
static FILE _stdout = { .fd = 1, .eof = 0, .error = 0 };
static FILE _stderr = { .fd = 2, .eof = 0, .error = 0 };

FILE *stdin  = &_stdin;
FILE *stdout = &_stdout;
FILE *stderr = &_stderr;
