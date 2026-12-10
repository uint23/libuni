#include "uni.h"

#include <string.h>

#include "uni.h"
#include "backend.h"

size_t
unilen(const char *s)
{
	return unilen_n(s, strlen(s));
}

size_t
unilen_n(const char* s, size_t n)
{
	size_t len, count, step;

	for (len = 0; (len < n) && (s[len] != '\0'); len++)
		;

	count = 0;

	while (len > 0) {
		step = backend_next_grapheme(s, len);
		s += step;
		len -= step;
		count++;
	}

	return count;
}

