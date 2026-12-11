#undef NDEBUG
#include <assert.h>
#include <stdio.h>
#include <uni.h>

int
main(void)
{
	const char buf[] = { '\xE6', '\x97', '\xA5' };

	/* size in bytes of the first grapheme */
	assert(unichrsize("") == 0);
	assert(unichrsize("e\xCC\x81" "a") == 3);

	/* byte limits */
	assert(unichrsize_n("hello", 0) == 0);
	assert(unichrsize_n("e\xCC\x81", 1) == 1);
	assert(unichrsize_n("e\xCC\x81", 3) == 3);

	/* nul termination */
	assert(unichrsize_n("", 10) == 0);
	assert(unichrsize_n("a\0b", 3) == 1);

	/* unterminated buffer */
	assert(unichrsize_n(buf, sizeof(buf)) == 3);

	puts(__FILE__ ": \033[32mOK\033[0m");

	return 0;
}

