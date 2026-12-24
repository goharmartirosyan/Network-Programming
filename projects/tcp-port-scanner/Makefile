CC ?= cc
CFLAGS ?= -std=c11 -Wall -Wextra -Wpedantic -O2
PYTHON ?= python3

.PHONY: all test clean

all: build/port-scanner

build/port-scanner: src/port-scanner.c
	mkdir -p build
	$(CC) $(CPPFLAGS) $(CFLAGS) $< $(LDFLAGS) $(LDLIBS) -o $@

test: all
	$(PYTHON) tests/test_scanner.py build/port-scanner

clean:
	$(RM) build/port-scanner
