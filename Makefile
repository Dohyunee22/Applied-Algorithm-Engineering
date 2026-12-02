CC ?= cc
CFLAGS ?= -std=c17 -O2 -Wall -Wextra -Wpedantic -Werror

MODULES = 01-deadlock-detection 02-pid-optimization 03-process-scheduling 04-event-scheduler 05-network-routing 06-floyd-warshall
TARGETS = $(addprefix build/,$(MODULES))

.PHONY: all test clean

all: $(TARGETS)

build:
	mkdir -p build

build/%: %/main.c common/input.h | build
	$(CC) $(CFLAGS) $< -o $@ -lm

test: all
	python3 tests/run_tests.py

clean:
	rm -rf build
