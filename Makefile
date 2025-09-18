CC := gcc
SHELL := /usr/bin/env
.SHELLFLAGS := -S bash -c

CFLAGS = -std=c2x -Wall -Wextra -Wpedantic -pedantic-errors -fanalyzer -Wanalyzer-too-complex -ggdb -g3 -O0

CFLAGS +=
LDLIBS +=
LDFLAGS +=


.PHONY: all docs c clean v val valgrind

all: main

docs:
	doxygen ./Doxyfile

c clean:
	rm -rvf main $(wildcard *.o) docs

v val valgrind:
	$(MAKE) all
	valgrind --leak-check=yes ./main
