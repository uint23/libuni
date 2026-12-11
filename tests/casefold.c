#undef NDEBUG
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <uni.h>

int
main(void)
{
	const char buf[] = { 'A', 'B' };
	char input[] = "Straße";
	char* a;
	char* b;
	unierror_type err = UNIERROR_NORM_UNKNOWN_TYPE;

	/* independent allocated results and unchanged input */
	a = unicasefold(input, &err);
	assert(err == UNIERROR_OK);
	b = unicasefold(input, NULL);
	assert(a != NULL && b != NULL);
	assert(a != input && b != input && a != b);
	assert(strcmp(a, "strasse") == 0);
	assert(strcmp(b, a) == 0);
	assert(strcmp(input, "Straße") == 0);
	free(a);
	free(b);

	/* byte limits */
	a = unicasefold_n(buf, sizeof(buf), NULL);
	assert(a != NULL && strcmp(a, "ab") == 0);
	free(a);
	a = unicasefold_n("A\0B", 3, NULL);
	assert(a != NULL && strcmp(a, "a") == 0);
	free(a);
	a = unicasefold_n("A", 0, NULL);
	assert(a != NULL && strcmp(a, "") == 0);
	free(a);

	/* failure */
	assert(unicasefold("\xFF", &err) == NULL);
	assert(err == UNIERROR_NORM_INVALID_UTF8);
	assert(unicasefold_n("é", 1, &err) == NULL);
	assert(err == UNIERROR_NORM_INVALID_UTF8);

	puts(__FILE__ ": \033[32mOK\033[0m");

	return 0;
}

