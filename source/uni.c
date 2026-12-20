#include "uni.h"

#include <string.h>
#include <stdlib.h>

#include "backend.h"

/* ansi c doesn't provide strnlen */
static size_t
strlen_n(const char* s, size_t n)
{
	size_t len;

	for (len = 0; len < n && s[len] != '\0'; len++)
		;

	return len;
}

static const char*
at(const char* s, size_t i, size_t n, size_t (*size)(const char*, size_t))
{
	size_t step;

	while (n > 0 && *s) {
		if (i == 0)
			return s;

		step = size(s, n);
		s += step;
		n -= step;
		i--;
	}

	return NULL;
}

static size_t
len(const char* s, size_t n, size_t (*size)(const char*, size_t))
{
	size_t len, count, step;

	len = strlen_n(s, n);
	count = 0;

	while (len > 0) {
		step = size(s, len);
		s += step;
		len -= step;
		count++;
	}

	return count;
}

static const char*
next(const char* s, size_t n, size_t (*size)(const char*, size_t))
{
	size_t step;

	step = size(s, n);
	if (step == 0 || step == n || s[step] == '\0')
		return NULL;

	return s + step;
}

/* NFD(casefold(NFD(s))) */
static char*
foldnorm(const char* s, size_t n, unierror_type* error)
{
	char* a;
	char* b;

	a = uninorm_n(s, n, UNI_NFD, error);
	if (!a)
		return NULL;

	b = unicasefold(a, error);
	free(a);
	if (!b)
		return NULL;

	a = uninorm(b, UNI_NFD, error);
	free(b);

	return a;
}

static int
cmp(const char* s1, const char* s2, size_t n, int fold, unierror_type* error)
{
	char* a;
	char* b;
	int result;

	a = fold ? foldnorm(s1, n, error) : uninorm_n(s1, n, UNI_NFC, error);
	if (!a)
		return 2;

	b = fold ? foldnorm(s2, n, error) : uninorm_n(s2, n, UNI_NFC, error);
	if (!b) {
		free(a);
		return 2;
	}

	result = strcmp(a, b);
	free(a);
	free(b);

	return (result > 0) - (result < 0);
}

static const char*
findstr(const char* s, const char* sub, size_t n, int reverse, unierror_type* error)
{
	char* needle;
	char* grapheme;
	const char* p;
	const char* found;
	size_t len, remaining, step, size, offset;

	needle = uninorm(sub, UNI_NFC, error);
	if (!needle)
		return NULL;

	len = strlen(needle);
	found = NULL;
	if (len == 0) {
		free(needle);
		return s;
	}

	n = strlen_n(s, n);
	while (n > 0) {
		p = s;
		remaining = n;
		offset = 0;

		while (remaining > 0 && offset < len) {
			step = unichrsize_n(p, remaining);
			grapheme = uninorm_n(p, step, UNI_NFC, error);
			if (!grapheme) {
				free(needle);
				return NULL;
			}

			size = strlen(grapheme);
			if (size > len - offset ||
			    memcmp(grapheme, needle + offset, size) != 0) {
				free(grapheme);
				break;
			}

			free(grapheme);
			offset += size;
			p += step;
			remaining -= step;
		}

		if (offset == len) {
			found = s;
			if (!reverse)
				break;
		}

		step = unichrsize_n(s, n);
		s += step;
		n -= step;
	}

	free(needle);
	return found;
}

const char*
uniat(const char* s, size_t i)
{
	return uniat_n(s, i, (size_t)-1);
}

const char*
uniat_n(const char* s, size_t i, size_t n)
{
	return at(s, i, n, unichrsize_n);
}

int
unicasecmp(const char* s1, const char* s2, unierror_type* error)
{
	return unicasecmp_n(s1, s2, (size_t)-1, error);
}

int
unicasecmp_n(const char* s1, const char* s2, size_t n, unierror_type* error)
{
	return cmp(s1, s2, n, 1, error);
}

char*
unicasefold(const char* s, unierror_type* error)
{
	return unicasefold_n(s, strlen(s), error);
}

char*
unicasefold_n(const char* s, size_t n, unierror_type* error)
{
	seterr(UNIERROR_OK);
	return backend_casefold(s, strlen_n(s, n), error);
}

size_t
unichrsize(const char* s)
{
	return unichrsize_n(s, (size_t)-1);
}

size_t
unichrsize_n(const char* s, size_t n)
{
	if (n == 0 || *s == '\0')
		return 0;

	return backend_next_grapheme(s, n);
}

int
unicmp(const char* s1, const char* s2, unierror_type* error)
{
	return unicmp_n(s1, s2, (size_t)-1, error);
}

int
unicmp_n(const char* s1, const char* s2, size_t n, unierror_type* error)
{
	return cmp(s1, s2, n, 0, error);
}

const char*
unierror(unierror_type error)
{
	switch (error) {
	case UNIERROR_OK: return "no error";

	case UNIERROR_NORM_UNKNOWN_TYPE: return "unknown normalisation type";
	case UNIERROR_INVALID_UTF8: return "invalid UTF-8";
	case UNIERROR_ALLOCATION_FAILED: return "failed to allocate memory";
	case UNIERROR_SIZE_OVERFLOW: return "size overflow";

	case UNIERROR_LAST:
	default: return "unknown error";
	}
}

size_t
unilen(const char *s)
{
	return unilen_n(s, strlen(s));
}

size_t
unilen_n(const char* s, size_t n)
{
	return len(s, n, unichrsize_n);
}

const char*
uninext(const char* s)
{
	return uninext_n(s, (size_t)-1);
}

const char*
uninext_n(const char* s, size_t n)
{
	return next(s, n, unichrsize_n);
}

char*
uninorm(const char* s, uninorm_type form, unierror_type* error)
{
	return uninorm_n(s, strlen(s), form, error);
}

char*
uninorm_n(const char* s, size_t n, uninorm_type form, unierror_type* error)
{
	size_t len;

	seterr(UNIERROR_OK);

	if (form != UNI_NFC && form != UNI_NFD &&
	    form != UNI_NFKC && form != UNI_NFKD) {
		seterr(UNIERROR_NORM_UNKNOWN_TYPE);
		return NULL;
	}

	len = strlen_n(s, n);
	return backend_normalise(s, len, form, error);
}

const char*
uniprev(const char* s, const char* p)
{
	return uniprev_n(s, p, (size_t)-1);
}

const char*
uniprev_n(const char* s, const char* p, size_t n)
{
	size_t step;

	while (n > 0 && s < p && *s) {
		step = unichrsize_n(s, n);
		if (s + step == p)
			return s;

		s += step;
		n -= step;
	}

	return NULL;
}

const char*
unirstr(const char* s, const char* sub, unierror_type* error)
{
	return unirstr_n(s, sub, (size_t)-1, error);
}

const char*
unirstr_n(const char* s, const char* sub, size_t n, unierror_type* error)
{
	return findstr(s, sub, n, 1, error);
}

const char*
uniruneat(const char* s, size_t i)
{
	return uniruneat_n(s, i, (size_t)-1);
}

const char*
uniruneat_n(const char* s, size_t i, size_t n)
{
	return at(s, i, n, unirunesize_n);
}

size_t
unirunedec(const char* s, unirune* rune)
{
	return unirunedec_n(s, (size_t)-1, rune);
}

size_t
unirunedec_n(const char* s, size_t n, unirune* rune)
{
	if (n == 0 || !rune)
		return 0;

	return backend_rune_dec(s, n, rune);
}

size_t
uniruneenc(char* s, unirune rune)
{
	return uniruneenc_n(s, 4, rune);
}

size_t
uniruneenc_n(char* s, size_t n, unirune rune)
{
	return backend_rune_enc(s, n, rune);
}

size_t
unirunelen(const char* s)
{
	return unirunelen_n(s, strlen(s));
}

size_t
unirunelen_n(const char* s, size_t n)
{
	return len(s, n, unirunesize_n);
}

const char*
unirunenext(const char* s)
{
	return unirunenext_n(s, (size_t)-1);
}

const char*
unirunenext_n(const char* s, size_t n)
{
	return next(s, n, unirunesize_n);
}

const char*
uniruneprev(const char* s, const char* p)
{
	return uniruneprev_n(s, p, (size_t)-1);
}

const char*
uniruneprev_n(const char* s, const char* p, size_t n)
{
	const char* q;
	size_t offset, step, i;

	if (p <= s)
		return NULL;

	offset = (size_t)(p - s);
	if (offset > n)
		return NULL;

	/* a rune is at most 4 bytes long */
	for (i = 1; i <= 4 && i <= offset; i++) {
		q = p - i;
		if (*q == '\0')
			return i == 1 ? NULL : p - 1;

		/* p is in the middle of a rune */
		step = unirunesize_n(q, n - (size_t)(q - s));
		if (step > i)
			return NULL;

		/* q is not a continuation byte */
		if (((unsigned char)*q & 0xC0) != 0x80) {
			if (step == i)
				return q;
			break;
		}
	}

	return p - 1;
}

size_t
unirunesize(const char* s)
{
	return unirunesize_n(s, (size_t)-1);
}

size_t
unirunesize_n(const char* s, size_t n)
{
	if (n == 0 || *s == '\0')
		return 0;

	return backend_next_rune(s, n);
}

const char*
unistr(const char* s, const char* sub, unierror_type* error)
{
	return unistr_n(s, sub, (size_t)-1, error);
}

const char*
unistr_n(const char* s, const char* sub, size_t n, unierror_type* error)
{
	return findstr(s, sub, n, 0, error);
}

void
unitable(const char* s, size_t** table, size_t* len, unierror_type* error)
{
	unitable_n(s, (size_t)-1, table, len, error);
}

void
unitable_n(const char* s, size_t n, size_t** table, size_t* len, unierror_type* error)
{
	size_t slen, i, off;
	size_t* tmp;

	seterr(UNIERROR_OK);

	slen = unilen_n(s, n);

	if (slen >= (size_t)-1 / sizeof(**table)) {
		seterr(UNIERROR_SIZE_OVERFLOW);
		return;
	}

	if (!*table || *len < slen) {
		tmp = realloc(*table, sizeof(**table) * (slen + 1));
		if (!tmp) {
			seterr(UNIERROR_ALLOCATION_FAILED);
			return;
		}
		*table = tmp;
	}

	off = 0;

	for (i = 0; i < slen; i++) {
		(*table)[i] = off;
		off += unichrsize_n(s + off, n - off);
	}

	(*table)[slen] = off;
	*len = slen;
}

int
univalid(const char* s)
{
	return univalid_n(s, strlen(s));
}

int
univalid_n(const char* s, size_t n)
{
	return backend_valid_utf8(s, n);
}

