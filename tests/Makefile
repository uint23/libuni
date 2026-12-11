.POSIX:

CC = cc
CFLAGS = -std=c99 -Wall -Wextra
CPPFLAGS = -I../include
LDFLAGS = -L../build -L../vendor/libgrapheme
LIBS = -luni -lgrapheme

TESTS = at charsize len valid

all: ${TESTS}

.c:
	${CC} ${CPPFLAGS} ${CFLAGS} ${LDFLAGS} -o $@ $< ${LIBS}

test: all
	set -e; for t in ${TESTS}; do ./$$t; done

clean:
	rm -f ${TESTS}

${TESTS}: ../build/libuni.a ../vendor/libgrapheme/libgrapheme.a

