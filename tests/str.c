#undef NDEBUG
#include <assert.h>
#include <stdio.h>
#include <uni.h>

int
main(void)
{
	const char* s = "ae\xCC\x81日é日";
	const char buf[] = { 'a', 'b', 'c' };
	unierror_type err = UNIERROR_NORM_UNKNOWN_TYPE;

	/* canonical matches and original byte offsets */
	assert(unistr(s, "é日", &err) == s + 1);
	assert(err == UNIERROR_OK);
	assert(unistr(s, "日é", NULL) == s + 4);
	assert(unirstr(s, "é日", NULL) == s + 7);
	assert(unirstr(s, "é", NULL) == s + 7);
	assert(unirstr(s, "x", &err) == NULL);
	assert(err == UNIERROR_OK);
	assert(unirstr(s, "", NULL) == s);
	assert(unistr(s, "e", &err) == NULL);
	assert(err == UNIERROR_OK);
	assert(unistr(s, "\xCC\x81", NULL) == NULL);
	assert(unistr(s, "", NULL) == s);
	assert(unistr("aaab", "aab", NULL) != NULL);

	/* byte limits */
	assert(unistr_n(s, "é日", 4, NULL) == NULL);
	assert(unistr_n(s, "é日", 7, NULL) == s + 1);
	assert(unirstr_n(s, "é日", 7, NULL) == s + 1);
	assert(unirstr_n(buf, "bc", sizeof(buf), NULL) == buf + 1);
	assert(unistr_n(buf, "bc", sizeof(buf), NULL) == buf + 1);
	assert(unistr_n("a\0bc", "bc", 4, NULL) == NULL);
	assert(unistr_n(s, "", 0, NULL) == s);

	/* failure */
	assert(unistr(s, "\xFF", &err) == NULL);
	assert(err == UNIERROR_NORM_INVALID_UTF8);
	assert(unistr("a\xFF", "ab", &err) == NULL);
	assert(err == UNIERROR_NORM_INVALID_UTF8);
	assert(unirstr("a\xFF", "a", &err) == NULL);
	assert(err == UNIERROR_NORM_INVALID_UTF8);
	assert(unistr_n("é", "é", 1, &err) == NULL);
	assert(err == UNIERROR_NORM_INVALID_UTF8);

	puts(__FILE__ ": \033[32mOK\033[0m");

	return 0;
}

