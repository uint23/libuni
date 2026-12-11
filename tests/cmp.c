#undef NDEBUG
#include <assert.h>
#include <stdio.h>
#include <uni.h>

int
main(void)
{
	const char a[] = { '\xC3', '\xA9', 'x' };
	const char b[] = { 'e', '\xCC', '\x81' };
	unierror_type err = UNIERROR_NORM_UNKNOWN_TYPE;

	/* canonical comparison */
	assert(unicmp("é", "e\xCC\x81", &err) == 0);
	assert(err == UNIERROR_OK);
	assert(unicmp("a", "b", &err) == -1);
	assert(unicmp("b", "a", &err) == 1);
	assert(unicmp("", "", &err) == 0);
	assert(unicmp("a", "ab", &err) == -1);

	/* byte limits */
	assert(unicmp_n("é", "e\xCC\x81", 3, &err) == 0);
	assert(unicmp_n("abc", "abd", 2, &err) == 0);
	assert(unicmp_n("a", "b", 0, &err) == 0);
	assert(unicmp_n("a\0x", "a\0y", 3, &err) == 0);
	assert(unicmp_n("é", "e\xCC\x81", 100, &err) == 0);
	assert(unicmp_n(a, b, sizeof(a), &err) == 1);

	/* failure */
	assert(unicmp("\xFF", "a", &err) > 1);
	assert(err == UNIERROR_NORM_INVALID_UTF8);
	assert(unicmp("a", "\xFF", &err) > 1);
	assert(err == UNIERROR_NORM_INVALID_UTF8);
	assert(unicmp_n("a", "é", 1, &err) > 1);
	assert(err == UNIERROR_NORM_INVALID_UTF8);
	assert(unicmp("\xFF", "a", NULL) > 1);
	assert(unicmp("a", "b", &err) == -1);
	assert(err == UNIERROR_OK);

	/* canonical caseless comparison */
	assert(unicasecmp("Straße", "STRASSE", &err) == 0);
	assert(err == UNIERROR_OK);
	assert(unicasecmp("É", "e\xCC\x81", NULL) == 0);
	assert(unicasecmp("A", "b", NULL) == -1);
	assert(unicasecmp("B", "a", NULL) == 1);
	assert(unicasecmp_n("Abx", "aBy", 2, NULL) == 0);
	assert(unicasecmp_n(a, b, sizeof(a), NULL) == 1);
	assert(unicasecmp_n("A\0x", "a\0y", 3, NULL) == 0);
	assert(unicasecmp_n("A", "b", 0, NULL) == 0);
	assert(unicasecmp("a", "\xFF", &err) > 1);
	assert(err == UNIERROR_NORM_INVALID_UTF8);
	assert(unicasecmp_n("é", "a", 1, &err) > 1);
	assert(err == UNIERROR_NORM_INVALID_UTF8);
	assert(unicasecmp("A", "a", &err) == 0);
	assert(err == UNIERROR_OK);

	puts(__FILE__ ": \033[32mOK\033[0m");

	return 0;
}

