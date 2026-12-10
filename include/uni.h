#ifndef UNI_H
#define UNI_H

#include <stddef.h>

/* get the length of a string s. returns number of graphemes s contains */
size_t unilen(const char* s);

/* get the length of a string s, limited to reading n bytes. returns number of
 * graphemes s contains */
size_t unilen_n(const char* s, size_t n);

#endif /* UNI_H */

