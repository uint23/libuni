#undef NDEBUG
#include <assert.h>
#include <stdio.h>
#include <uni.h>

int
main(void)
{
	const char buf[] = { '\xE6', '\x97', '\xA5' };

	/* empty, ascii strings */
	assert(unicharsize("") == 0);
	assert(unicharsize("a") == 1);
	assert(unicharsize("hello") == 1);

	/* variable width utf8 */
	assert(unicharsize("é") == 2);
	assert(unicharsize("日") == 3);
	assert(unicharsize("😀") == 4);

	/* multi rune graphemes */
	assert(unicharsize("e\xCC\x81") == 3);
	assert(unicharsize("🇯🇵") == 8);
	assert(unicharsize("👨‍👩‍👧‍👦") == 25);
	assert(unicharsize("\r\n") == 2);

	/* only the first grapheme */
	assert(unicharsize("日本語") == 3);
	assert(unicharsize("🇯🇵abc") == 8);
	assert(unicharsize("a🇯🇵") == 1);

	/* byte limits */
	assert(unicharsize_n("hello", 0) == 0);
	assert(unicharsize_n("hello", 1) == 1);
	assert(unicharsize_n("hello", 5) == 1);
	assert(unicharsize_n("日本語", 3) == 3);
	assert(unicharsize_n("日本語", 6) == 3);
	assert(unicharsize_n("🇯🇵", 8) == 8);
	assert(unicharsize_n("\r\n", 1) == 1);
	assert(unicharsize_n("\r\n", 2) == 2);

	/* NUL termination */
	assert(unicharsize_n("", 10) == 0);
	assert(unicharsize_n("a\0b", 3) == 1);
	assert(unicharsize_n("a", 100) == 1);

	/* Unterminated buffer */
	assert(unicharsize_n(buf, sizeof(buf)) == 3);

	puts(__FILE__ ": \033[32mOK\033[0m");

	return 0;
}

