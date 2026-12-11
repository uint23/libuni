#undef NDEBUG
#include <assert.h>
#include <stdio.h>
#include <uni.h>

int
main(void)
{
	const char buf[] = { '\xE6', '\x97', '\xA5' };

	/* validate the entire string */
	assert(univalid(""));
	assert(univalid("aé日😀"));
	assert(!univalid("a\xFF" "b"));

	/* byte limits */
	assert(univalid_n("\xFF", 0));
	assert(univalid_n("a\xFF", 1));
	assert(!univalid_n("a\xFF", 2));
	assert(!univalid_n("é", 1));
	assert(univalid_n("é", 2));

	/* nul termination */
	assert(univalid("a\0\xFF"));
	assert(univalid_n("a\0\xFF", 3));
	assert(univalid_n("", 100));
	assert(univalid_n("é", 100));

	/* unterminated buffer */
	assert(!univalid_n(buf, 2));
	assert(univalid_n(buf, sizeof(buf)));

	puts(__FILE__ ": \033[32mOK\033[0m");

	return 0;
}
