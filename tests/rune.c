#undef NDEBUG
#include <assert.h>
#include <stdio.h>
#include <uni.h>

int
main(void)
{
	const char* s = "ae\xCC\x81日";
	const char buf[] = { 'a', '\xC3', '\xA9' };
	const char bad[] = { '\xFF', '\x80', 'a', '\0' };

	/* rune and grapheme distinction */
	assert(unilen(s) == 3);
	assert(unirunelen(s) == 4);
	assert(uniruneat(s, 2) == s + 2);
	assert(uniruneat(s, 4) == NULL);
	assert(unirunesize(s + 2) == 2);
	assert(unirunesize("") == 0);
	assert(unirunenext(s + 1) == s + 2);
	assert(unirunenext(s + 4) == NULL);
	assert(uniruneprev(s, s + 7) == s + 4);
	assert(uniruneprev(s, s + 4) == s + 2);
	assert(uniruneprev(s, s + 3) == NULL);
	assert(uniruneprev(s, s) == NULL);

	/* byte limits */
	assert(uniruneat_n(buf, 1, sizeof(buf)) == buf + 1);
	assert(uniruneat_n(buf, 2, sizeof(buf)) == NULL);
	assert(unirunelen_n(buf, sizeof(buf)) == 2);
	assert(unirunesize_n(buf + 1, 2) == 2);
	assert(unirunesize_n(buf, 0) == 0);
	assert(unirunenext_n(buf, sizeof(buf)) == buf + 1);
	assert(unirunenext_n(buf + 1, 2) == NULL);
	assert(uniruneprev_n(buf, buf + 3, sizeof(buf)) == buf + 1);
	assert(uniruneprev_n(buf, buf + 3, 2) == NULL);
	assert(uniruneprev_n(buf, buf + 2, 2) == buf + 1);

	/* invalid bytes */
	assert(unirunelen(bad) == 3);
	assert(uniruneprev(bad, bad + 2) == bad + 1);
	assert(uniruneprev(bad, bad + 1) == bad);
	assert(unirunelen_n("a\0b", 3) == 1);

	puts(__FILE__ ": \033[32mOK\033[0m");

	return 0;
}

