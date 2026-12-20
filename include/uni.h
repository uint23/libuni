#ifndef UNI_H
#define UNI_H

#include <stddef.h>
#include <limits.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef enum {
	UNI_NFC,  /* canonical composition */
	UNI_NFD,  /* canonical decomposition */
	UNI_NFKC, /* compatibility composition */
	UNI_NFKD  /* compatibility decomposition */
} uninorm_type;

typedef enum {
	UNIERROR_OK,

	UNIERROR_NORM_UNKNOWN_TYPE,
	UNIERROR_INVALID_UTF8,
	UNIERROR_ALLOCATION_FAILED,
	UNIERROR_SIZE_OVERFLOW,

	UNIERROR_LAST
} unierror_type;

#ifdef UNI_LEAST_U32_HEADER
	#include UNI_LEAST_U32_HEADER
#endif
#ifdef UNI_LEAST_U32
	typedef UNI_LEAST_U32 unirune;
#elif UINT_MAX >= 0xFFFFFFFFUL
	typedef unsigned int unirune;
#elif ULONG_MAX >= 0xFFFFFFFFUL
	typedef unsigned long unirune;
#else
	#error No unsigned integer type of at least 32 bits available
#endif

/* Returns a pointer to the i^th grapheme in s. Returns NULL if i is out of bounds */
const char* uniat(const char* s, size_t i);

/* Returns a pointer to the i^th grapheme in s, reading at most n bytes. Return
   NULL if i is out of bounds */
const char* uniat_n(const char* s, size_t i, size_t);

/* Returns
    -1 if s1 < s2
     0 if s1 = s2
     1 if s1 > s2
   Returns 2 and sets error (if provided) on failure
   Note: Both strings are NFD normalised, case folded and NFD normalised
         again before comparison */
int unicasecmp(const char* s1, const char* s2, unierror_type* error);

/* Returns
    -1 if s1 < s2
     0 if s1 = s2
     1 if s1 > s2
   reading at most n bytes from each string. Returns 2 and sets error (if
   provided) on failure
   Note: Both strings are NFD normalised, case folded and NFD normalised
         again before comparison */
int unicasecmp_n(const char* s1, const char* s2, size_t n, unierror_type* error);

/* Returns a newly allocated, case folded string. Returns NULL and sets error
   (if provided) on failure. The returned string is dynamically allocated */
char* unicasefold(const char* s, unierror_type* error);

/* Returns a newly allocated, case folded string, reading at most n bytes.
   Returns NULL and sets error (if provided) on failure. The returned string
   is dynamically allocated */
char* unicasefold_n(const char* s, size_t n, unierror_type* error);

/* Returns the size in bytes of the first grapheme in s */
size_t unichrsize(const char* s);

/* Returns the size of the first grapheme in s in bytes, reading at most n bytes. */
size_t unichrsize_n(const char* s, size_t n);

/* Returns
    -1 if s1 < s2
     0 if s1 = s2
     1 if s1 > s2
   Returns 2 and sets error (if provided) on failure
   Note: Both strings are NFC normalised before comparison. For byte-for-byte
         comparison, use strcmp() */
int unicmp(const char* s1, const char* s2, unierror_type* error);

/* Returns
    -1 if s1 < s2
     0 if s1 = s2
     1 if s1 > s2
   reading at most n bytes from each string. Returns 2 and sets error (if
   provided) on failure
   Note: Both strings are NFC normalised before comparison. For byte-for-byte
         comparison, use strcmp() */
int unicmp_n(const char* s1, const char* s2, size_t n, unierror_type* error);

/* Returns a string with the error message */
const char* unierror(unierror_type error);

/* Returns the length of a string s in graphemes */
size_t unilen(const char* s);

/* Returns the length of a string s in graphemes, reading at most n bytes */
size_t unilen_n(const char* s, size_t n);

/* Returns a pointer to the next grapheme in s. Returns NULL if there is no
   next grapheme */
const char* uninext(const char* s);

/* Returns a pointer to the next grapheme in s, reading at most n bytes.
   Returns NULL if there is no next grapheme */
const char* uninext_n(const char* s, size_t n);

/* Returns a newly allocated, normalised string. Returns NULL and sets error
   (if provided) on failure. The returned string should be freed */
char* uninorm(const char* s, uninorm_type form, unierror_type* error);

/* Returns a newly allocated, normalised string, reading at most n bytes.
   Returns NULL and sets error (if provided) on failure. The returned string
   should be freed */
char* uninorm_n(const char* s, size_t n, uninorm_type form, unierror_type* error);

/* Returns a pointer to the grapheme before p in s. Returns NULL if p is not a
   grapheme boundary or there is no previous grapheme */
const char* uniprev(const char* s, const char* p);

/* Returns a pointer to the grapheme before p in s, reading at most n bytes.
   Returns NULL if p is not a grapheme boundary or there is no
   previous grapheme */
const char* uniprev_n(const char* s, const char* p, size_t n);

/* Returns a pointer to the last occurrence of the substring sub in s. Returns
   NULL if not found. Returns NULL and sets error (if provided) on failure.
   Note: Both strings are NFC normalised before comparison. Only whole
         graphemes are matched. Returns s if sub is empty */
const char* unirstr(const char* s, const char* sub, unierror_type* error);

/* Returns a pointer to the last occurrence of the substring sub in s, reading
   at most n bytes from s. Returns NULL if not found. Returns NULL and sets
   error (if provided) on failure.
   Note: Both strings are NFC normalised before comparison. Only whole
         graphemes are matched. Returns s if sub is empty */
const char* unirstr_n(const char* s, const char* sub, size_t n, unierror_type* error);

/* Returns a pointer to the i^th rune in s. Returns NULL if i is out of bounds */
const char* uniruneat(const char* s, size_t i);

/* Returns a pointer to the i^th rune in s, reading at most n bytes. Returns
   NULL if i is out of bounds */
const char* uniruneat_n(const char* s, size_t i, size_t n);

/* Returns the number of bytes read after decoding the first rune of s into
   rune. Returns 0 on failure */
size_t unirunedec(const char* s, unirune* rune);

/* Returns the number of bytes read after decoding the first rune of s into
   rune, reading at most n bytes. Returns 0 on failure */
size_t unirunedec_n(const char* s, size_t n, unirune* rune);

/* Returns the number of bytes written after encoding rune into s. Returns 0 on
   failure.
   Note: s must have space for at least 4 bytes. No nul terminator is written */
size_t uniruneenc(char* s, unirune rune);

/* Returns the number of bytes written after encoding rune into s, reading at
   most n bytes. Returns 0 on failure.
   Note: s must have space for at least 4 bytes. No nul terminator is written */
size_t uniruneenc_n(char* s, size_t n, unirune rune);

/* Returns the length of a string s in runes */
size_t unirunelen(const char* s);

/* Returns the length of a string s in runes, reading at most n bytes */
size_t unirunelen_n(const char* s, size_t n);

/* Returns a pointer to the next rune in s. Returns NULL if there is no
   next rune */
const char* unirunenext(const char* s);

/* Returns a pointer to the next rune in s, reading at most n bytes.
   Returns NULL if there is no next rune */
const char* unirunenext_n(const char* s, size_t n);

/* Returns a pointer to the rune before p in s. Returns NULL if p is not a
   rune boundary or there is no previous rune */
const char* uniruneprev(const char* s, const char* p);

/* Returns a pointer to the rune before p in s, reading at most n bytes.
   Returns NULL if p is not a rune boundary or there is no previous rune */
const char* uniruneprev_n(const char* s, const char* p, size_t n);

/* Returns the size in bytes of the first rune in s */
size_t unirunesize(const char* s);

/* Returns the size of the first rune in s in bytes, reading at most n bytes */
size_t unirunesize_n(const char* s, size_t n);

/* Returns a pointer to the first occurrence of the substring sub in s. Returns
   NULL if not found. Returns NULL and sets error (if provided) on failure.
   Note: Both strings are NFC normalised before comparison. Only whole
         graphemes are matched. Returns s if sub is empty */
const char* unistr(const char* s, const char* sub, unierror_type* error);

/* Returns a pointer to the first occurrence of the substring sub in s, reading
   at most n bytes from s. Returns NULL if not found. Returns NULL and sets
   error (if provided) on failure.
   Note: Both strings are NFC normalised before comparison. Only whole
         graphemes are matched. Returns s if sub is empty */
const char* unistr_n(const char* s, const char* sub, size_t n, unierror_type* error);

/* Creates a table of offsets for string s. Table is dynamically allocated */
void unitable(const char* s, size_t** table, size_t* len, unierror_type* error);

/* Creates a table of offsets for string s, reading at most n bytes. The table
   is dynamically allocated */
void unitable_n(const char* s, size_t n, size_t** table, size_t* len, unierror_type* error);

/* Returns 1 if provided string is valid. Returns 0 if not valid */
int univalid(const char* s);

/* Returns 1 if provided string is valid, reading at most n bytes. Returns 0 if
   not valid */
int univalid_n(const char* s, size_t n);

#ifdef __cplusplus
}
#endif

#endif /* UNI_H */

