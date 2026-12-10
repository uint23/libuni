#ifndef UNI_H
#define UNI_H

#include <stddef.h>

/* representation of a single grapheme */
typedef struct unichar unichar;

struct unichar {
	const char* chr;
	size_t      len;
};

/* Return the size in bytes of the first grapheme in s */
size_t unicharsize(const char* s);

/* Return the size of the first grapheme in s in bytes, reading at most n bytes. */
size_t unicharsize_n(const char* s, size_t n);

/* Returns the length of a string s in graphemes */
size_t unilen(const char* s);

/* Returns the length of a string s in graphemes, reading at most n bytes */
size_t unilen_n(const char* s, size_t n);

#endif /* UNI_H */

