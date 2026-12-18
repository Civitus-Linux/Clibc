#include <stddef.h>

void *memmove(void *dst, const void *src, size_t n)
{
	register char *s = (char *)dst;
	register const char *p = (const char *)src;

	if (p >= s) {
		while (n) {
			*s++ = *p++;
			--n;
		}
	} else {
		while (n) {
			--n;
			s[n] = p[n];
		}
	}

	return dst;
}
