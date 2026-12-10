#ifndef UNI_H
#define UNI_H

typedef struct String String;

struct String {
	const char* raw; /* raw c-string */
};

String string(const char* str);

#endif /* UNI_H */

