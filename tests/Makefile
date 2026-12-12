.POSIX:

CC = cc
CFLAGS = -std=c99 -Wall -Wextra
CPPFLAGS = -I../include
LDFLAGS = -L../build -L../vendor/utf8proc
LIBS = -luni -lutf8proc

TESTS = at casefold charsize cmp iter len norm rune str valid

all: ${TESTS}

.c:
	${CC} ${CPPFLAGS} ${CFLAGS} ${LDFLAGS} -o $@ $< ${LIBS}

test: all
	set -e; for t in ${TESTS}; do ./$$t; done

clean:
	rm -f ${TESTS}

${TESTS}: ../build/libuni.a ../vendor/utf8proc/libutf8proc.a

