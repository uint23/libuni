#include <grapheme.h>

#include "backend.h"

size_t
backend_next_grapheme(const char* s, size_t len)
{
	return grapheme_next_character_break_utf8(s, len);
}

