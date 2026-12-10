#undef NDEBUG
#include <assert.h>
#include <stdio.h>
#include <uni.h>

int
main(void)
{
	const char* ascii = "hello";
	const char* japanese = "こんにちは";
	const char* mixed = "aé日😀";
	const char* combining = "e\xCC\x81" "a";
	const char* emoji = "a🇯🇵b";
	const char* family = "👨‍👩‍👧‍👦a";
	const char buf[] = { 'a', 'b', 'c' };

	/* ascii */
	assert(uniat(ascii, 0) == ascii);
	assert(uniat(ascii, 1) == ascii + 1);
	assert(uniat(ascii, 4) == ascii + 4);

	/* multibyte characters */
	assert(uniat(japanese, 0) == japanese);
	assert(uniat(japanese, 1) == japanese + 3);
	assert(uniat(japanese, 4) == japanese + 12);

	/* mixed character sizes */
	assert(uniat(mixed, 0) == mixed);
	assert(uniat(mixed, 1) == mixed + 1);
	assert(uniat(mixed, 2) == mixed + 3);
	assert(uniat(mixed, 3) == mixed + 6);

	/* multi rune graphemes */
	assert(uniat(combining, 0) == combining);
	assert(uniat(combining, 1) == combining + 3);
	assert(uniat(emoji, 1) == emoji + 1);
	assert(uniat(emoji, 2) == emoji + 9);
	assert(uniat(family, 1) == family + 25);

	/* out of bounds */
	assert(uniat("", 0) == NULL);
	assert(uniat(ascii, 5) == NULL);
	assert(uniat(ascii, 100) == NULL);
	assert(uniat(japanese, 5) == NULL);
	assert(uniat(mixed, 4) == NULL);
	assert(uniat(emoji, 3) == NULL);
	assert(uniat(ascii, (size_t)-1) == NULL);

	/* nul termination */
	assert(uniat("a\0b", 1) == NULL);

	/* bounded ascii */
	assert(uniat_n(ascii, 0, 0) == NULL);
	assert(uniat_n(ascii, 0, 1) == ascii);
	assert(uniat_n(ascii, 2, 3) == ascii + 2);
	assert(uniat_n(ascii, 3, 3) == NULL);
	assert(uniat_n(ascii, 4, 5) == ascii + 4);
	assert(uniat_n(ascii, 4, 100) == ascii + 4);
	assert(uniat_n(ascii, 5, 100) == NULL);

	/* bounded multibyte characters */
	assert(uniat_n(japanese, 0, 3) == japanese);
	assert(uniat_n(japanese, 1, 6) == japanese + 3);
	assert(uniat_n(japanese, 2, 6) == NULL);
	assert(uniat_n(japanese, 4, 15) == japanese + 12);
	assert(uniat_n(japanese, 5, 15) == NULL);

	/* bounded mixed character sizes */
	assert(uniat_n(mixed, 0, 1) == mixed);
	assert(uniat_n(mixed, 1, 3) == mixed + 1);
	assert(uniat_n(mixed, 2, 6) == mixed + 3);
	assert(uniat_n(mixed, 3, 10) == mixed + 6);
	assert(uniat_n(mixed, 4, 10) == NULL);

	/* bounded multi rune graphemes */
	assert(uniat_n(combining, 0, 3) == combining);
	assert(uniat_n(combining, 1, 3) == NULL);
	assert(uniat_n(combining, 1, 4) == combining + 3);
	assert(uniat_n(emoji, 1, 9) == emoji + 1);
	assert(uniat_n(emoji, 2, 9) == NULL);
	assert(uniat_n(emoji, 2, 10) == emoji + 9);
	assert(uniat_n(family, 1, 25) == NULL);
	assert(uniat_n(family, 1, 26) == family + 25);

	/* bounded out of bounds */
	assert(uniat_n("", 0, 0) == NULL);
	assert(uniat_n("", 0, 100) == NULL);
	assert(uniat_n(ascii, 100, 5) == NULL);
	assert(uniat_n(ascii, (size_t)-1, 5) == NULL);

	/* bounded nul termination */
	assert(uniat_n("a\0b", 1, 3) == NULL);
	assert(uniat_n("\0abc", 0, 4) == NULL);

	/* unterminated buffer */
	assert(uniat_n(buf, 0, 0) == NULL);
	assert(uniat_n(buf, 0, sizeof(buf)) == buf);
	assert(uniat_n(buf, 1, sizeof(buf)) == buf + 1);
	assert(uniat_n(buf, 2, sizeof(buf)) == buf + 2);
	assert(uniat_n(buf, 3, sizeof(buf)) == NULL);

	puts(__FILE__ ": \033[32mOK\033[0m");

	return 0;
}

