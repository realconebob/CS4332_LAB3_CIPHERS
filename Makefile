CC := gcc
SHELL := /usr/bin/env
.SHELLFLAGS := -S bash -c

CFLAGS = -std=c2x -Wall -Wextra -Wpedantic -pedantic-errors -fanalyzer -ggdb -g3 -O0

CFLAGS 	+= $$(pkg-config --cflags libsodium)
LDFLAGS += $$(pkg-config --libs-only-L libsodium)
LDLIBS 	+= $$(pkg-config --libs-only-l libsodium)

# TODO: Make a hidden folder for tracking updated files. Unity builds can get weird out of date problems if this isn't tracked

.PHONY: all docs c clean v val valgrind t test

all: main

main: main.c shared.c substitution.c permutation.c
	$(CC) $(LDFLAGS) $(CFLAGS) main.c $(LOADLIBES) $(LDLIBS) -o main
# ugly but works for now

tests: tests.c shared.c substitution.c permutation.c
	$(CC) $(LDFLAGS) $(CFLAGS) tests.c $(LOADLIBES) $(LDLIBS) -o tests

docs:
	doxygen .Doxyfile

c clean:
	rm -rvf main tests docs $(wildcard *.o)

v val valgrind:
	$(MAKE) all
	valgrind --leak-check=yes ./main

t test:
	$(MAKE) tests
	valgrind --leak-check=yes ./tests
