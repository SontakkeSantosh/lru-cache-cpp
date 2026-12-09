CXX      ?= g++
CXXFLAGS ?= -std=c++17 -Wall -Wextra -Wpedantic -O2 -pthread

all: build/lru_demo build/lru_tests

build:
	mkdir -p build

build/lru_demo: src/main.cpp src/lru_cache.hpp | build
	$(CXX) $(CXXFLAGS) src/main.cpp -o $@

# Tests are built without NDEBUG so assert() stays active.
build/lru_tests: tests/test_lru_cache.cpp src/lru_cache.hpp | build
	$(CXX) $(CXXFLAGS) -UNDEBUG tests/test_lru_cache.cpp -o $@

test: build/lru_tests
	./build/lru_tests

run: build/lru_demo
	./build/lru_demo

clean:
	rm -rf build

.PHONY: all test run clean
