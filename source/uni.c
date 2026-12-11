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

static const char*
findchr(const char* s, const char* c, size_t n, int reverse, unierror_type* error)
{
	const char* found;
	char* needle;
	char* grapheme;
	size_t step;
	int equal;

	needle = uninorm(c, UNI_NFC, error);
	if (!needle)
		return NULL;

	if (!*needle || unichrsize(needle) != strlen(needle)) {
		free(needle);
		seterr(UNIERROR_CHR_INVALID_GRAPHEME);
		return NULL;
	}

	found = NULL;
	n = strlen_n(s, n);
	while (n > 0) {
		step = unichrsize_n(s, n);
		grapheme = uninorm_n(s, step, UNI_NFC, error);
		if (!grapheme) {
			free(needle);
			return NULL;
		}

		equal = strcmp(grapheme, needle) == 0;
		free(grapheme);

		if (equal) {
			found = s;
			if (!reverse)
				break;
		}

		s += step;
		n -= step;
	}

	free(needle);
	return found;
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

		step = unichrsize_n(s, n);
		s += step;
		n -= step;
		i--;
	}

	return NULL;
}

const char*
unichr(const char* s, const char* c, unierror_type* error)
{
	return unichr_n(s, c, (size_t)-1, error);
}

const char*
unichr_n(const char* s, const char* c, size_t n, unierror_type* error)
{
	return findchr(s, c, n, 0, error);
}

size_t
unichrsize(const char* s)
{
	return unichrsize_n(s, (size_t)-1);
}

size_t
unichrsize_n(const char* s, size_t n)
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

	case UNIERROR_CHR_INVALID_GRAPHEME: return "Expected a single grapheme";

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

const char*
unirchr(const char* s, const char* c, unierror_type* error)
{
	return unirchr_n(s, c, (size_t)-1, error);
}

const char*
unirchr_n(const char* s, const char* c, size_t n, unierror_type* error)
{
	return findchr(s, c, n, 1, error);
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

