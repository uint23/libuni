#undef NDEBUG
#include <assert.h>
#include <stdio.h>
#include <uni.h>

int
main(void)
{
	const char* s = "ae\xCC\x81日";
	const char buf[] = { 'a', 'b', 'c' };

	/* grapheme indexing and pointer offsets */
	assert(uniat(s, 0) == s);
	assert(uniat(s, 1) == s + 1);
	assert(uniat(s, 2) == s + 4);
	assert(uniat(s, 3) == NULL);
	assert(uniat(s, (size_t)-1) == NULL);
	assert(uniat("", 0) == NULL);

	/* byte limits */
	assert(uniat_n(s, 0, 0) == NULL);
	assert(uniat_n(s, 1, 4) == s + 1);
	assert(uniat_n(s, 2, 4) == NULL);
	assert(uniat_n(s, 2, 100) == s + 4);
	assert(uniat_n(s, 3, 100) == NULL);
	assert(uniat_n(s, (size_t)-1, 4) == NULL);

	/* nul termination */
	assert(uniat("a\0b", 1) == NULL);
	assert(uniat_n("a\0b", 1, 3) == NULL);

	/* unterminated buffer */
	assert(uniat_n(buf, 2, sizeof(buf)) == buf + 2);
	assert(uniat_n(buf, 3, sizeof(buf)) == NULL);

	puts(__FILE__ ": \033[32mOK\033[0m");

	return 0;
}
