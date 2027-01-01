#include <string.h>

char *strtok_r(char *s, const char *delim, char **saveptr)
{
  if (s == NULL) s=*saveptr;
  if (s == NULL) return NULL;
  s =s+strspn(s,delim);
  if (*s == '\0')
  {
    *saveptr = NULL;
    return NULL;
  }
  char *t=s;
  s= s+strcspn(s,delim);
  if (*s != '\0')
  {
    *s = '\0';
    *saveptr=s+1;
  }
  else *saveptr=NULL;
  return t;
}
