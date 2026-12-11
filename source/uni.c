#include "uni.h"

#include <string.h>

#include "uni.h"
#include "backend.h"

const char*
uniat(const char* s, size_t i)
{
	return uniat_n(s, i, (size_t)-1);
}

const char*
uniat_n(const char* s, size_t i, size_t n)
{
	size_t step;

	while (n > 0 && *s) {
		if (i == 0)
			return s;

		step = unicharsize_n(s, n);
		s += step;
		n -= step;
		i--;
	}

	return NULL;
}

size_t
unicharsize(const char* s)
{
	return unicharsize_n(s, (size_t)-1);
}

size_t
unicharsize_n(const char* s, size_t n)
{
	if (n == 0 || *s == '\0')
		return 0;

	return backend_next_grapheme(s, n);
}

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

int
univalid(const char* s)
{
	return univalid_n(s, strlen(s));
}

int
univalid_n(const char* s, size_t n)
{
	return backend_valid_utf8(s, n);
}

