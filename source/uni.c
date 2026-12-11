#include "uni.h"

#include <string.h>

#include "uni.h"
#include "backend.h"

static size_t
strlen_n(const char* s, size_t n)
{
	size_t len;

	for (len = 0; len < n && s[len] != '\0'; len++)
		;

	return len;
}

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

	len = strlen_n(s, n);
	count = 0;

	while (len > 0) {
		step = backend_next_grapheme(s, len);
		s += step;
		len -= step;
		count++;
	}

	return count;
}

char*
uninorm(const char* s, uninorm_type form)
{
	return uninorm_n(s, strlen(s), form);
}

char*
uninorm_n(const char* s, size_t n, uninorm_type form)
{
	size_t len;

	if (form != UNI_NFC && form != UNI_NFD)
		return NULL;

	len = strlen_n(s, n);
	return backend_normalise(s, len, form == UNI_NFC);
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

