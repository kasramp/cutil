CC = gcc
CFLAGS = -std=c11 -Wall -Wextra -Werror -g -Isrc -Iunity/src
SANITIZE = -fsanitize=address,undefined
SRC = $(wildcard src/*.c)
OBJS = $(patsubst src/%.c,build/%.o,$(SRC))
TESTS = $(patsubst test/%.c,build/%,$(wildcard test/Test*.c))

.PHONY: all test lib demo clean
all: lib

# every test binary runs; any failing test fails the build
test: $(TESTS)
	@for t in $(TESTS); do ./$$t || exit 1; done

build/Test%: test/Test%.c $(SRC) unity/src/unity.c | build
	$(CC) $(CFLAGS) $(SANITIZE) $^ -o $@

demo: build/demo
	./build/demo

build/demo: demo/main.c $(SRC) | build
	$(CC) $(CFLAGS) $(SANITIZE) $^ -o $@

lib: build/libcutil.a

build/libcutil.a: $(OBJS) | build
	ar rcs $@ $^

build/%.o: src/%.c | build
	$(CC) $(CFLAGS) -c $< -o $@

build:
	mkdir -p build

clean:
	rm -rf build
