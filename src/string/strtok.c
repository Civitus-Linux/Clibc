#include <string.h>

static char *l = NULL;

char *strtok(char *s, const char *delim)
{
  if (s == NULL) s = l;
  if (s == NULL) return NULL;
  s = s + strspn(s, delim);
  if (*s == '\0')
  {
    l = NULL;
    return NULL;
  }
  char *t = s;
  s = s + strcspn(s, delim);
  if (*s != '\0') {
    *s = '\0';
    l = s + 1;
  } else {
    l = NULL;
  }
  return t;
}
