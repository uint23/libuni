#include <stdint.h>
#include <utf8proc.h>

#include "backend.h"

static utf8proc_ssize_t
decodelen(size_t n)
{
	if (n == (size_t)-1)
		return -1;
	if (n > (size_t)PTRDIFF_MAX)
		return PTRDIFF_MAX;
	return (utf8proc_ssize_t)n;
}

static char*
map(const char* s, size_t n, unsigned int options, unierror_type* error)
{
	utf8proc_uint8_t* out;
	utf8proc_ssize_t result;

	if (n > (size_t)PTRDIFF_MAX) {
		seterr(UNIERROR_NORM_SIZE_OVERFLOW);
		return NULL;
	}

	result = utf8proc_map((const utf8proc_uint8_t*)s, (utf8proc_ssize_t)n, &out, options);
	if (result < 0) {
		switch (result) {
		case UTF8PROC_ERROR_NOMEM:
			seterr(UNIERROR_NORM_ALLOCATION_FAILED);
			break;
		case UTF8PROC_ERROR_OVERFLOW:
			seterr(UNIERROR_NORM_SIZE_OVERFLOW);
			break;
		default:
			seterr(UNIERROR_NORM_INVALID_UTF8);
			break;
		}
		return NULL;
	}

	return (char*)out;
}

size_t
backend_next_grapheme(const char* s, size_t n)
{
	utf8proc_int32_t prev, curr, state;
	utf8proc_ssize_t step;
	size_t pos, next, limit;
	const utf8proc_uint8_t* str;

	if (n == 0 || *s == '\0')
		return 0;

	str = (const utf8proc_uint8_t*)s;
	limit = n;
	step = utf8proc_iterate(str, decodelen(n), &prev);
	if (step <= 0)
		return 1;

	pos = (size_t)step;
	state = 0;
	while (pos < limit && s[pos] != '\0') {
		step = utf8proc_iterate(str + pos, decodelen(limit == (size_t)-1 ? limit : limit - pos), &curr);
		if (step <= 0)
			break;

		next = pos + (size_t)step;
		if (utf8proc_grapheme_break_stateful(prev, curr, &state))
			break;

		pos = next;
		prev = curr;
	}

	return pos;
}

size_t
backend_next_rune(const char* s, size_t n)
{
	utf8proc_int32_t rune;
	utf8proc_ssize_t step;

	step = utf8proc_iterate((const utf8proc_uint8_t*)s, decodelen(n), &rune);
	return step > 0 ? (size_t)step : 1;
}

size_t
backend_rune_dec(const char* s, size_t n, unirune* rune)
{
	utf8proc_int32_t r;
	utf8proc_ssize_t step;

	step = utf8proc_iterate((const utf8proc_uint8_t*)s, decodelen(n), &r);
	if (step <= 0)
		return 0;

	*rune = (unirune)r;
	return (size_t)step;
}

size_t
backend_rune_enc(char* s, size_t n, unirune rune)
{
	utf8proc_uint8_t buf[4];
	utf8proc_ssize_t step;
	size_t i;

	/* check range before converting to i32 */
	if (rune > 0x10FFFFUL || !utf8proc_codepoint_valid((utf8proc_int32_t)rune))
		return 0;

	step = utf8proc_encode_char((utf8proc_int32_t)rune, buf);
	if (step <= 0 || (size_t)step > n)
		return 0;

	for (i = 0; i < (size_t)step; i++)
		s[i] = (char)buf[i];

	return (size_t)step;
}

int
backend_valid_utf8(const char* s, size_t n)
{
	utf8proc_int32_t rune;
	utf8proc_ssize_t step;

	while (n > 0 && *s) {
		step = utf8proc_iterate((const utf8proc_uint8_t*)s, decodelen(n), &rune);
		if (step <= 0)
			return 0;

		s += step;
		n -= (size_t)step;
	}

	return 1;
}

char*
backend_casefold(const char* s, size_t n, unierror_type* error)
{
	return map(s, n, UTF8PROC_CASEFOLD, error);
}

char*
backend_normalise(const char* s, size_t n, uninorm_type form, unierror_type* error)
{
	unsigned int options;

	options = UTF8PROC_STABLE;
	options |= (form == UNI_NFC || form == UNI_NFKC) ? UTF8PROC_COMPOSE : UTF8PROC_DECOMPOSE;
	if (form == UNI_NFKC || form == UNI_NFKD)
		options |= UTF8PROC_COMPAT;

	return map(s, n, options, error);
}
