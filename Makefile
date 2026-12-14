.DEFAULT_GOAL := all
.SUFFIXES:
.PHONY: all run test clean

CC := clang
CXX := clang++

CFLAGS := -Wall -Wextra
CXXFLAGS := -std=c++17 -Wall -Wextra
DEPFLAGS := -MMD -MP

GTEST_PREFIX ?= $(shell brew --prefix googletest)

OBJS := $(patsubst src/%.c,build/%.o,$(wildcard src/*.c))
TEST_OBJS := $(patsubst tests/%.cpp,build/tests/%.o,$(wildcard tests/*.cpp))
TEST_CORE_OBJS := build/boid.o build/vector2.o

all: build/main

build/main: $(OBJS)
	$(CC) $(LDFLAGS) -o $@ $^ -lncurses $(LDLIBS)

build/test_runner: $(TEST_OBJS) $(TEST_CORE_OBJS)
	$(CXX) $(LDFLAGS) -L$(GTEST_PREFIX)/lib -o $@ $^ -lgtest_main -lgtest $(LDLIBS)

build/%.o: src/%.c | build
	$(CC) $(CPPFLAGS) $(CFLAGS) $(DEPFLAGS) -c $< -o $@

build/tests/%.o: tests/%.cpp | build/tests
	$(CXX) $(CPPFLAGS) -Iinclude -I$(GTEST_PREFIX)/include \
		$(CXXFLAGS) $(DEPFLAGS) -c $< -o $@

build build/tests:
	mkdir -p $@

run: build/main
	./$<

test: build/test_runner
	./$<

clean:
	rm -rf build

-include $(OBJS:.o=.d) $(TEST_OBJS:.o=.d)