#undef NDEBUG
#include <assert.h>
#include <stdio.h>
#include <uni.h>

int
main(void)
{
	const char* s = "ae\xCC\x81日";
	const char buf[] = { 'a', 'b', 'c' };
	const char nul[] = { 'a', '\0', 'b' };

	/* grapheme traversal and pointer offsets */
	assert(uninext(s) == s + 1);
	assert(uninext(s + 1) == s + 4);
	assert(uninext(s + 4) == NULL);
	assert(uninext("") == NULL);
	assert(uniprev(s, s + 7) == s + 4);
	assert(uniprev(s, s + 4) == s + 1);
	assert(uniprev(s, s + 1) == s);
	assert(uniprev(s, s) == NULL);
	assert(uniprev(s, s + 2) == NULL);

	/* byte limits */
	assert(uninext_n(buf, sizeof(buf)) == buf + 1);
	assert(uninext_n(buf + 2, 1) == NULL);
	assert(uninext_n(buf, 0) == NULL);
	assert(uniprev_n(buf, buf + 3, sizeof(buf)) == buf + 2);
	assert(uniprev_n(buf, buf + 2, 1) == NULL);
	assert(uniprev_n(buf, buf + 1, 0) == NULL);

	/* nul termination */
	assert(uninext_n(nul, sizeof(nul)) == NULL);
	assert(uniprev_n(nul, nul + 2, sizeof(nul)) == NULL);

	puts(__FILE__ ": \033[32mOK\033[0m");

	return 0;
}

