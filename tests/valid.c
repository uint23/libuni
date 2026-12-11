#undef NDEBUG
#include <assert.h>
#include <stdio.h>
#include <uni.h>

int
main(void)
{
	const char buf[] = { '\xE6', '\x97', '\xA5' };

	/* valid strings */
	assert(univalid(""));
	assert(univalid("hello"));
	assert(univalid("é"));
	assert(univalid("こんにちは"));
	assert(univalid("😀"));
	assert(univalid("aé日😀"));

	/* multi rune graphemes */
	assert(univalid("e\xCC\x81"));
	assert(univalid("🇯🇵"));
	assert(univalid("👨‍👩‍👧‍👦"));

	/* replacement character */
	assert(univalid("\xEF\xBF\xBD"));
	assert(univalid("a\xEF\xBF\xBD" "b"));

	/* invalid bytes */
	assert(!univalid("\xFF"));
	assert(!univalid("\xFE"));
	assert(!univalid("\x80"));
	assert(!univalid("\xBF"));
	assert(!univalid("a\xFF" "b"));

	/* invalid continuation bytes */
	assert(!univalid("\xC2\x41"));
	assert(!univalid("\xE6\x41\xA5"));
	assert(!univalid("\xF0\x9F\x41\x80"));

	/* overlong encodings */
	assert(!univalid("\xC0\x80"));
	assert(!univalid("\xC1\xBF"));
	assert(!univalid("\xE0\x80\x80"));
	assert(!univalid("\xF0\x80\x80\x80"));

	/* surrogate code points */
	assert(!univalid("\xED\xA0\x80"));
	assert(!univalid("\xED\xBF\xBF"));

	/* scalar value boundaries */
	assert(univalid("\xED\x9F\xBF"));
	assert(univalid("\xEE\x80\x80"));
	assert(univalid("\xF4\x8F\xBF\xBF"));
	assert(!univalid("\xF4\x90\x80\x80"));
	assert(!univalid("\xF5\x80\x80\x80"));

	/* truncated sequences */
	assert(!univalid("\xC2"));
	assert(!univalid("\xE6"));
	assert(!univalid("\xE6\x97"));
	assert(!univalid("\xF0\x9F\x98"));

	/* bounded strings */
	assert(univalid_n("", 0));
	assert(univalid_n("hello", 0));
	assert(univalid_n("hello", 3));
	assert(univalid_n("hello", 100));
	assert(univalid_n("é", 2));
	assert(univalid_n("日", 3));
	assert(univalid_n("😀", 4));

	/* bounded truncated sequences */
	assert(!univalid_n("é", 1));
	assert(!univalid_n("日", 1));
	assert(!univalid_n("日", 2));
	assert(!univalid_n("😀", 1));
	assert(!univalid_n("😀", 2));
	assert(!univalid_n("😀", 3));

	/* bounded invalid bytes */
	assert(univalid_n("a\xFF", 1));
	assert(!univalid_n("a\xFF", 2));
	assert(univalid_n("\xFF", 0));

	/* bounded replacement character */
	assert(univalid_n("\xEF\xBF\xBD", 3));
	assert(!univalid_n("\xEF\xBF\xBD", 2));

	/* nul termination */
	assert(univalid("a\0\xFF"));
	assert(univalid_n("a\0\xFF", 3));
	assert(univalid_n("", 100));

	/* unterminated buffer */
	assert(univalid_n(buf, 0));
	assert(!univalid_n(buf, 1));
	assert(!univalid_n(buf, 2));
	assert(univalid_n(buf, sizeof(buf)));

	puts(__FILE__ ": \033[32mOK\033[0m");

	return 0;
}

