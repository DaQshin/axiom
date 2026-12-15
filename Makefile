CXX := g++
CXXFLAGS := -std=c++20 -O2 -Wall -Wextra -Wpedantic
CXXFLAGS_BENCH := -std=c++20 -O3 -march=native -DNDEBUG
INC := -Iinclude
HEADERS := $(wildcard include/axiom/*.h)
TEST_SOURCES := $(wildcard tests/*/*/*.cc)
TEST_HEADERS := $(wildcard tests/*/*/*.h)
TEST_LIBS := -lCatch2Main -lCatch2
MODE ?= prod

ifeq ($(MODE),debug)
    CXXFLAGS := -std=c++20 -g -O0 -Wall -Wextra -Wpedantic
endif

.PHONY: all clean scratch bench test

all: build/axiom build/tests
scratch: build/scratch
bench: build/bench

build:
	mkdir -p build

build/axiom: src/main.cc src/lexer.cc $(HEADERS) | build
	$(CXX) $(CXXFLAGS) $(INC) src/main.cc src/lexer.cc -o $@

build/tests: $(TEST_SOURCES) $(TEST_HEADERS) src/lexer.cc $(HEADERS) | build
	$(CXX) $(CXXFLAGS) $(INC) $(TEST_SOURCES) src/lexer.cc -o $@ $(TEST_LIBS)

test: build/tests
	./build/tests

build/bench: benchmarks/lexer_bench.cc benchmarks/parser_bench.cc src/lexer.cc src/parser.cc $(HEADERS) | build
	$(CXX) $(CXXFLAGS_BENCH) $(INC) benchmarks/lexer_bench.cc benchmarks/parser_bench.cc src/lexer.cc src/parser.cc -o $@

build/scratch: scratch/parser_exp.cc src/lexer.cc $(HEADERS) | build
	$(CXX) $(CXXFLAGS) $(INC) scratch/parser_exp.cc src/lexer.cc -o $@

clean:
	rm -rf build
