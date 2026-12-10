.POSIX:

CC = cc
CFLAGS = -ansi -Wall -Wextra -Wpedantic
CPPFLAGS = -I../include
LDFLAGS = -L../build -L../vendor/libgrapheme
LIBS = -luni -lgrapheme

TESTS = 1 2 3

all: ${TESTS}

.c:
	${CC} ${CPPFLAGS} ${CFLAGS} ${LDFLAGS} -o $@ $< ${LIBS}

test: all
	set -e; for t in ${TESTS}; do ./$$t; done

clean:
	rm -f ${TESTS}

${TESTS}: ../build/libuni.a ../vendor/libgrapheme/libgrapheme.a

