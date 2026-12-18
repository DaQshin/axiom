CXX := g++
CXXFLAGS := -std=c++20 -O2 -Wall -Wextra -Wpedantic
CXXFLAGS_BENCH := -std=c++20 -O3 -march=native -DNDEBUG
INC := -Iinclude

HEADERS := $(wildcard include/axiom/*.h)
SOURCE_FILES := $(wildcard src/*.cc)
FILTERED_SOURCE_FILES := $(filter-out src/main.cc, $(SOURCE_FILES))
TEST_SOURCES := $(wildcard tests/*/*/*.cc)
TEST_HEADERS := $(wildcard tests/*.h tests/*/*.h)
TEST_LIBS := -lCatch2Main -lCatch2

MODE ?= release

ifeq ($(MODE),debug)
    CXXFLAGS := -std=c++20 -g -O0 -Wall -Wextra -Wpedantic
endif

.PHONY: all clean scratch bench test

all: build/axiom build/tests
scratch: build/scratch
bench: build/bench

build:
	mkdir -p build

build/axiom: $(SOURCE_FILES) $(HEADERS) | build
	$(CXX) $(CXXFLAGS) $(INC) $(SOURCE_FILES) -o $@

build/tests: $(TEST_SOURCES) $(TEST_HEADERS) $(FILTERED_SOURCE_FILES) $(HEADERS) | build
	$(CXX) $(CXXFLAGS) $(INC) $(TEST_SOURCES) $(FILTERED_SOURCE_FILES) -o $@ $(TEST_LIBS)

test: build/tests
	./build/tests

build/bench: benchmarks/lexer_bench.cc benchmarks/parser_bench.cc $(FILTERED_SOURCE_FILES) $(HEADERS) | build
	$(CXX) $(CXXFLAGS_BENCH) $(INC) benchmarks/lexer_bench.cc benchmarks/parser_bench.cc $(FILTERED_SOURCE_FILES) -o $@

build/scratch: scratch/parser_exp.cc src/parser.cc src/lexer.cc $(HEADERS) | build
	$(CXX) $(CXXFLAGS) $(INC) scratch/parser_exp.cc src/parser.cc src/lexer.cc -o $@

clean:
	rm -rf build
