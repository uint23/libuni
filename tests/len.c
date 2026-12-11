#undef NDEBUG
#include <assert.h>
#include <stdio.h>
#include <uni.h>

int
main(void)
{
	const char buf[] = { 'a', '\xC3', '\xA9' };

	/* count graphemes rather than bytes or runes */
	assert(unilen("") == 0);
	assert(unilen("hello") == 5);
	assert(unilen("ae\xCC\x81日") == 3);

	/* byte limits */
	assert(unilen_n("ae\xCC\x81日", 0) == 0);
	assert(unilen_n("ae\xCC\x81日", 4) == 2);
	assert(unilen_n("ae\xCC\x81日", 100) == 3);

	/* nul termination */
	assert(unilen("abc\0def") == 3);
	assert(unilen_n("abc\0def", 7) == 3);
	assert(unilen_n("", 10) == 0);

	/* unterminated buffer */
	assert(unilen_n(buf, sizeof(buf)) == 2);

	puts(__FILE__ ": \033[32mOK\033[0m");

	return 0;
}
