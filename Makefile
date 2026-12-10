.POSIX:

CC = cc
AR = ar

CFLAGS = -Wall -Wextra -Wpedantic -O2
CPPFLAGS = -Iinclude -Ivendor/libgrapheme

SRC = source/uni.c
HDR = include/uni.h source/backend.h

LIBGRAPHEME = vendor/libgrapheme/libgrapheme.a
BACKEND = source/backend_libgrapheme.c
BACKEND_STD = -std=c99

OBJ = build/uni.o build/backend.o
OUT = build/libuni.a

all: ${OUT}

${OUT}: ${OBJ} ${LIBGRAPHEME}
	${AR} rcs $@ ${OBJ}

build/uni.o: ${SRC} ${HDR}
	mkdir -p build
	${CC} ${CPPFLAGS} ${CFLAGS} -ansi -c ${SRC} -o $@

build/backend.o: ${BACKEND} ${HDR} ${LIBGRAPHEME}
	mkdir -p build
	${CC} ${CPPFLAGS} ${CFLAGS} ${BACKEND_STD} -c ${BACKEND} -o $@

${LIBGRAPHEME}:
	cd vendor/libgrapheme && ./configure && ${MAKE}

clean:
	rm -rf build

distclean: clean
	cd vendor/libgrapheme && ${MAKE} clean

tests: ${OUT}
	cd tests && ${MAKE} test

