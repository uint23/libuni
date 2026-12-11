#include <stdint.h>
#include <utf8proc.h>

#include "backend.h"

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
	step = utf8proc_iterate(str, n == (size_t)-1 ? -1 :
	    (utf8proc_ssize_t)(n > (size_t)PTRDIFF_MAX ? PTRDIFF_MAX : n),
	    &prev);
	if (step <= 0)
		return 1;

	pos = (size_t)step;
	state = 0;
	while (pos < limit && s[pos] != '\0') {
		step = utf8proc_iterate(str + pos,
		    limit == (size_t)-1 ? -1 :
		    (utf8proc_ssize_t)(limit - pos > (size_t)PTRDIFF_MAX ?
		    PTRDIFF_MAX : limit - pos), &curr);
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

int
backend_valid_utf8(const char* s, size_t n)
{
	utf8proc_int32_t rune;
	utf8proc_ssize_t step;
	size_t len;

	while (n > 0 && *s) {
		len = n > (size_t)PTRDIFF_MAX ? (size_t)PTRDIFF_MAX : n;
		step = utf8proc_iterate((const utf8proc_uint8_t*)s,
		    (utf8proc_ssize_t)len, &rune);
		if (step <= 0)
			return 0;
		s += step;
		n -= (size_t)step;
	}

	return 1;
}

