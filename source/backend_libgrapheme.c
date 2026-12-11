#include <stdio.h>
#include <grapheme.h>

#include "backend.h"

size_t
backend_next_grapheme(const char* s, size_t len)
{
	return grapheme_next_character_break_utf8(s, len);
}

int
backend_valid_utf8(const char* s, size_t n)
{
	uint_least32_t rune;
	size_t step;

	while (n > 0 && *s) {
		step = grapheme_decode_utf8(s, n, &rune);

		if (step == 0 || step > n)
			return 0;

		/* in case the decoded value is U+FFFD (replacement character
		   OR GRAPHEME_INVALID_CODEPOINT), must also check the original
		   bytes */
		if (rune == 0xFFFD &&
		   (step != 3 ||
		   (unsigned char)s[0] != 0xEF ||
		   (unsigned char)s[1] != 0xBF ||
		   (unsigned char)s[2] != 0xBD))
			return 0;

		s += step;
		n -= step;
	}

	return 1;
}

