.POSIX:

CC = cc
AR = ar

CFLAGS = -Wall -Wextra -Wpedantic -O2
CPPFLAGS = -Iinclude -Ivendor/utf8proc

SRC = source/uni.c
HDR = include/uni.h source/backend.h

LIBUTF8PROC = vendor/utf8proc/libutf8proc.a
BACKEND = source/backend_utf8proc.c
BACKEND_STD = -std=c99

OBJ = build/uni.o build/backend.o
OUT = build/libuni.a

all: ${OUT}

${OUT}: ${OBJ} ${LIBUTF8PROC}
	${AR} rcs $@ ${OBJ}

build/uni.o: ${SRC} ${HDR}
	mkdir -p build
	${CC} ${CPPFLAGS} ${CFLAGS} -ansi -c ${SRC} -o $@

build/backend.o: ${BACKEND} ${HDR} ${LIBUTF8PROC}
	mkdir -p build
	${CC} ${CPPFLAGS} ${CFLAGS} ${BACKEND_STD} -c ${BACKEND} -o $@

${LIBUTF8PROC}:
	cd vendor/utf8proc && ${MAKE} libutf8proc.a

clean:
	rm -rf build

distclean: clean
	cd vendor/utf8proc && ${MAKE} clean

tests: ${OUT}
	cd tests && ${MAKE} test

