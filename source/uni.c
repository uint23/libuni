#include "uni.h"

#include <string.h>
#include <stdlib.h>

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

int
unicmp(const char* s1, const char* s2, unierror_type* error)
{
	return unicmp_n(s1, s2, (size_t)-1, error);
}

int
unicmp_n(const char* s1, const char* s2, size_t n, unierror_type* error)
{
	char* a;
	char* b;
	int result;

	seterr(UNIERROR_OK);

	a = uninorm_n(s1, n, UNI_NFC, error);
	if (!a)
		return 2;

	b = uninorm_n(s2, n, UNI_NFC, error);
	if (!b) {
		free(a);
		return 2;
	}

	result = strcmp(a, b);
	free(a);
	free(b);

	return (result > 0) - (result < 0);
}

const char*
unierror(unierror_type error)
{
	switch (error) {
	case UNIERROR_OK: return "No error";

	case UNIERROR_NORM_UNKNOWN_TYPE: return "Unknown normalisation type";
	case UNIERROR_NORM_INVALID_UTF8: return "Cannot normalise invalid UTF-8";
	case UNIERROR_NORM_ALLOCATION_FAILED: return "Failed to allocate normalised string";
	case UNIERROR_NORM_SIZE_OVERFLOW: return "Normalisation size overflow";

	case UNIERROR_LAST:
	default: return "Unknown error";
	}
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
uninorm(const char* s, uninorm_type form, unierror_type* error)
{
	return uninorm_n(s, strlen(s), form, error);
}

char*
uninorm_n(const char* s, size_t n, uninorm_type form, unierror_type* error)
{
	size_t len;

	seterr(UNIERROR_OK);

	if (form != UNI_NFC && form != UNI_NFD) {
		seterr(UNIERROR_NORM_UNKNOWN_TYPE);
		return NULL;
	}

	len = strlen_n(s, n);
	return backend_normalise(s, len, form == UNI_NFC, error);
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

