#include "uni.h"

String
string(const char* str)
{
	String new = { 0 };
	new.raw = str;

	return new;
}

