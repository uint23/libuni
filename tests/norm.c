#undef NDEBUG
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <uni.h>

static void
check(const char* s, uninorm_type form, const char* expected)
{
	char* result;
	unierror_type err = UNIERROR_NORM_UNKNOWN_TYPE;

	result = uninorm(s, form, &err);
	assert(result != NULL);
	assert(err == UNIERROR_OK);
	assert(strcmp(result, expected) == 0);
	free(result);
}

static void
check_n(const char* s, size_t n, uninorm_type form, const char* expected)
{
	char* result;
	unierror_type err = UNIERROR_NORM_UNKNOWN_TYPE;

	result = uninorm_n(s, n, form, &err);
	assert(result != NULL);
	assert(err == UNIERROR_OK);
	assert(strcmp(result, expected) == 0);
	free(result);
}

int
main(void)
{
	const char buf[] = { 'e', '\xCC', '\x81' };
	char input[] = "e\xCC\x81";
	char *a, *b;
	unierror_type err;

	/* form selection */
	check("e\xCC\x81", UNI_NFC, "\xC3\xA9");
	check("\xC3\xA9", UNI_NFD, "e\xCC\x81");
	check("", UNI_NFC, "");
	check("ﬁé", UNI_NFKC, "fié");
	check("ﬁé", UNI_NFKD, "fie\xCC\x81");
	check_n("ﬁx", 3, UNI_NFKC, "fi");
	check_n("ﬁx", 3, UNI_NFKD, "fi");

	/* byte limits */
	check_n("e\xCC\x81" "x", 3, UNI_NFC, "\xC3\xA9");
	check_n("hello", 0, UNI_NFC, "");
	check_n("hi", 100, UNI_NFC, "hi");
	check_n("e\0\xFF", 3, UNI_NFC, "e");
	check_n(buf, sizeof(buf), UNI_NFC, "\xC3\xA9");

	/* failure */
	assert(uninorm("\xFF", UNI_NFC, &err) == NULL);
	assert(err == UNIERROR_NORM_INVALID_UTF8);
	assert(uninorm_n("e\xCC\x81", 2, UNI_NFC, &err) == NULL);
	assert(err == UNIERROR_NORM_INVALID_UTF8);
	assert(uninorm("abc", (uninorm_type)-1, &err) == NULL);
	assert(err == UNIERROR_NORM_UNKNOWN_TYPE);
	assert(uninorm_n("abc", 3, (uninorm_type)-1, &err) == NULL);
	assert(err == UNIERROR_NORM_UNKNOWN_TYPE);
	assert(uninorm("\xFF", UNI_NFC, NULL) == NULL);

	/* independent allocated results and unchanged input */
	a = uninorm(input, UNI_NFC, &err);
	assert(err == UNIERROR_OK);
	b = uninorm(input, UNI_NFD, NULL);
	assert(a != NULL && b != NULL);
	assert(a != input && b != input && a != b);
	assert(strcmp(a, "\xC3\xA9") == 0);
	assert(strcmp(b, "e\xCC\x81") == 0);
	assert(strcmp(input, "e\xCC\x81") == 0);
	free(a);
	free(b);

	puts(__FILE__ ": \033[32mOK\033[0m");

	return 0;
}

