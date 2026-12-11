#undef NDEBUG
#include <assert.h>
#include <stdio.h>
#include <uni.h>

int
main(void)
{
	const char* s = "aé" "e\xCC\x81";
	const char buf[] = { 'a', 'b', 'a' };
	unierror_type err = UNIERROR_CHR_INVALID_GRAPHEME;

	/* canonical matches retain original byte offsets */
	assert(unichr(s, "e\xCC\x81", &err) == s + 1);
	assert(err == UNIERROR_OK);
	assert(unirchr(s, "é", &err) == s + 3);
	assert(unichr(s, "e", &err) == NULL);
	assert(err == UNIERROR_OK);
	assert(unirchr(s, "x", &err) == NULL);
	assert(unichr("", "a", NULL) == NULL);

	/* byte limits and unterminated buffers */
	assert(unichr_n(s, "é", 1, &err) == NULL);
	assert(unirchr_n(s, "é", 3, &err) == s + 1);
	assert(unichr_n(buf, "a", sizeof(buf), NULL) == buf);
	assert(unirchr_n(buf, "a", sizeof(buf), NULL) == buf + 2);
	assert(unichr_n("a", "a", 0, NULL) == NULL);
	assert(unirchr_n("a\0b", "b", 3, NULL) == NULL);

	/* failure */
	assert(unichr(s, "", &err) == NULL);
	assert(err == UNIERROR_CHR_INVALID_GRAPHEME);
	assert(unirchr(s, "ab", &err) == NULL);
	assert(err == UNIERROR_CHR_INVALID_GRAPHEME);
	assert(unichr(s, "\xFF", &err) == NULL);
	assert(err == UNIERROR_NORM_INVALID_UTF8);
	assert(unirchr("a\xFF", "a", &err) == NULL);
	assert(err == UNIERROR_NORM_INVALID_UTF8);
	assert(unichr_n(s, "é", 2, &err) == NULL);
	assert(err == UNIERROR_NORM_INVALID_UTF8);

	puts(__FILE__ ": \033[32mOK\033[0m");

	return 0;
}

