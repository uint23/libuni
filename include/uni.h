#ifndef UNI_H
#define UNI_H

#include <stddef.h>

typedef enum {
	UNI_NFC, /*  */
	UNI_NFD  /*  */
} uninorm_type;

/* Returns a pointer to the i^th grapheme in s. Returns NULL if i is out of bounds */
const char* uniat(const char* s, size_t i);

/* Returns a pointer to the i^th grapheme in s, reading at most n bytes. Return
   NULL if i is out of bounds */
const char* uniat_n(const char* s, size_t i, size_t);

/* Returns the size in bytes of the first grapheme in s */
size_t unicharsize(const char* s);

/* Returns the size of the first grapheme in s in bytes, reading at most n bytes. */
size_t unicharsize_n(const char* s, size_t n);

/* Returns the length of a string s in graphemes */
size_t unilen(const char* s);

/* Returns the length of a string s in graphemes, reading at most n bytes */
size_t unilen_n(const char* s, size_t n);

/* Returns a newly allocated, normalised string. Returns NULL on failure. The
   returned string must be freed */
char* uninorm(const char* s, uninorm_type form);

/* Returns a newly allocated, normalised string, reading at most n bytes.
   Returns NULL on failure. The returned string must be freed */
char* uninorm_n(const char* s, size_t n, uninorm_type form);

/* Returns 1 if provided string is valid. Returns 0 if not valid */
int univalid(const char* s);

/* Returns 1 if provided string is valid, reading at most n bytes. Returns 0 if
   not valid */
int univalid_n(const char* s, size_t n);

#endif /* UNI_H */

