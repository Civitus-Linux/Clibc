#include <string.h>
#include <stddef.h>

size_t strcspn(const char *s, const char *reject)
{
  size_t i=0;
  while (s[i] != '\0' && strchr(reject, s[i]) == 0) i++;
  return i;
}
