CXX := g++
CXXFLAGS := -std=c++20 -O2 -Wall -Wextra -Wpedantic
CXXFLAGS_BENCH := -std=c++20 -O3 -march=native -DNDEBUG
INC := -Iinclude

all: build/axiom build/tests build/bench
scratch: build/scratch

build:
	mkdir -p build

build/axiom: src/main.cpp src/lexer.cpp include/axiom/lexer.h | build
	$(CXX) $(CXXFLAGS) $(INC) src/main.cpp src/lexer.cpp -o $@

build/tests: tests/test_lexer.cpp src/lexer.cpp include/axiom/lexer.h | build
	$(CXX) $(CXXFLAGS) $(INC) tests/test_lexer.cpp src/lexer.cpp include/axiom/lexer.h -o $@

build/bench: benchmarks/lexer_bench.cpp | build
	$(CXX) $(CXXFLAGS_BENCH) $(INC) benchmarks/lexer_bench.cpp src/lexer.cpp include/axiom/lexer.h -o $@

build/scratch: scratch/dump.cpp | build
	$(CXX) $(CXXFLAGS_BENCH) $(INC) scratch/dump.cpp src/lexer.cpp include/axiom/lexer.h -o $@

clean:
	rm -rf build

.PHONY: all clean