#ifndef BACKEND_H
#define BACKEND_H

#include <stddef.h>
#include "uni.h"

#define seterr(type) do { if (error) *error = (type); } while (0)

size_t backend_next_grapheme(const char* s, size_t len);
size_t backend_next_rune(const char* s, size_t n);
size_t backend_rune_dec(const char* s, size_t n, unirune* rune);
size_t backend_rune_enc(char* s, size_t n, unirune rune);
int backend_valid_utf8(const char* s, size_t n);
char* backend_casefold(const char* s, size_t n, unierror_type* error);
char* backend_normalise(const char* s, size_t n, uninorm_type form, unierror_type* error);

#endif /* BACKEND_H */

