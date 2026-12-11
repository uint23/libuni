#ifndef BACKEND_H
#define BACKEND_H

#include <stddef.h>

size_t backend_next_grapheme(const char* s, size_t len);
int backend_valid_utf8(const char* s, size_t n);
char* backend_normalise(const char* s, size_t n, int compose);

#endif /* BACKEND_H */

