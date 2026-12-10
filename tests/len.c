#undef NDEBUG
#include <assert.h>
#include <stdio.h>
#include <uni.h>

int
main(void)
{
	assert(unilen("") == 0);
	assert(unilen("hello") == 5);
	assert(unilen("こんにちは") == 5);

	assert(unilen("e\xCC\x81") == 1);
	assert(unilen("🇯🇵") == 1);
	assert(unilen("👨‍👩‍👧‍👦") == 1);
	assert(unilen("a🇯🇵b") == 3);
	assert(unilen("\r\n") == 1);

	assert(unilen_n("", 10) == 0);
	assert(unilen_n("hello", 0) == 0);
	assert(unilen_n("hello", 3) == 3);
	assert(unilen_n("hello", 5) == 5);
	assert(unilen_n("hello", 10) == 5);
	assert(unilen_n("こんにちは", 6) == 2);
	assert(unilen_n("🇯🇵", 8) == 1);

	assert(unilen("abc\0def") == 3);
	assert(unilen_n("abc\0def", 7) == 3);

	assert(unilen_n("abc", 3) == 3);

	puts(__FILE__ ": \033[32mOK\033[0m");

	return 0;
}

