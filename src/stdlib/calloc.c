#include <errno.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

void *calloc(size_t nmemb, size_t size) {
  if (size != 0 && nmemb > (SIZE_MAX / size)) {
    errno = ENOMEM;
    return NULL;
  }

  size_t t = nmemb * size;

  int *p = malloc(t);

  if (p == NULL) return NULL;

  memset(p, 0, t);
  return p;
}
