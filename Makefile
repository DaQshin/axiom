CXX := g++
CXXFLAGS := -std=c++20 -O2 -Wall -Wextra -Wpedantic
CXXFLAGS_BENCH := -std=c++20 -O3 -march=native -DNDEBUG
INC := -Iinclude
HEADERS := $(wildcard include/axiom/*.h)

MODE ?= prod

ifeq ($(MODE), debug) 
	CXXFLAGS := -std=c++20 -g -O0 -Wall -Wextra -Wpedantic
endif

all: build/axiom build/tests 
scratch: build/scratch
bench: build/bench

build:
	mkdir -p build

build/axiom: src/main.cc src/lexer.cc $(HEADERS) | build
	$(CXX) $(CXXFLAGS) $(INC) src/main.cc src/lexer.cc -o $@

build/tests: tests/test_lexer.cc src/lexer.cc $(HEADERS) | build
	$(CXX) $(CXXFLAGS) $(INC) tests/test_lexer.cc src/lexer.cc -o $@

build/bench: benchmarks/lexer_bench.cc benchmarks/parser_bench.cc src/lexer.cc src/parser.cc $(HEADERS) | build
	$(CXX) $(CXXFLAGS_BENCH) $(INC) benchmarks/lexer_bench.cc benchmarks/parser_bench.cc src/lexer.cc src/parser.cc -o $@

build/scratch: scratch/parser_exp.cc src/lexer.cc $(HEADERS) | build
	$(CXX) $(CXXFLAGS) $(INC) scratch/parser_exp.cc src/lexer.cc -o $@

clean:
	rm -rf build

.PHONY: all clean