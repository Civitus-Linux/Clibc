#include <stddef.h>

void *memchr(const void *s, int c, size_t n)
{
	register const char *r = (const char *) s;

	while (n) {
		if (*r == ((char)c)) return (void *)r;
		++r;
		--n;
	}

	return NULL;
}