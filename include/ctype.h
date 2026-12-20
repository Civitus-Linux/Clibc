#ifndef _CTYPE_H
#define _CTYPE_H

#include <Clibc_Configuration.h>

int tolower(int c);
int toupper(int c);
int isalpha(int c);
int isdigit(int c);
int isalnum(int c);
int isupper(int c);
int islower(int c);
int isspace(int c);
int iscntrl(int c);
int isblank(int c);
int isprint(int c);
int isgraph(int c);
int ispunct(int c);
int isxdigit(int c);
int isascii(int c);
int toascii(int c);

#endif
