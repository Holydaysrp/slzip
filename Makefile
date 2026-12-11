# ---- compiler and flags ------------------------------------------------
CC   = gcc
CSTD = -std=c17 -D_POSIX_C_SOURCE=200809L
WARN = -Wall -Wextra -Wpedantic -Wshadow -Wconversion -Wmissing-prototypes

CFLAGS_DEBUG    = $(CSTD) $(WARN) -g -O0 -fsanitize=address,undefined \
                  -fno-omit-frame-pointer
CFLAGS_VALGRIND = $(CSTD) $(WARN) -g -O1
CFLAGS_RELEASE  = $(CSTD) $(WARN) -O2 -g -DNDEBUG

# ---- what to build -----------------------------------------------------
INC     = -Iinclude -Isrc
SRC     = $(wildcard src/*.c)
TESTS   = $(wildcard tests/*.c)
HEADERS = $(wildcard include/*.h src/*.h tests/*.h)
TOOLS = $(wildcard tools/*.c)

# ---- targets -----------------------------------------------------------
all: build/test_debug build/hexdump

build:
	mkdir -p build

build/test_debug: $(SRC) $(TESTS) $(HEADERS) $(TOOLS) | build
	$(CC) $(CFLAGS_DEBUG) $(INC) $(filter %.c,$^) -o $@

build/test_valgrind: $(SRC) $(TESTS) $(HEADERS) | build
	$(CC) $(CFLAGS_VALGRIND) $(INC) $(filter %.c,$^) -o $@

# Any tools/NAME.c becomes build/NAME, linked with the library code in src/
build/%: tools/%.c $(SRC) $(HEADERS) | build
	$(CC) $(CFLAGS_DEBUG) $(INC) $(filter %.c,$^) -o $@

test: build/test_debug
	./build/test_debug

valgrind: build/test_valgrind
	valgrind --leak-check=full --error-exitcode=1 ./build/test_valgrind

clean:
	rm -rf build

# Regenerate compile_commands.json for the editor (needs bear)
compdb:
	$(MAKE) clean
	bear -- $(MAKE) build/test_debug

.PHONY: all test valgrind clean compdb