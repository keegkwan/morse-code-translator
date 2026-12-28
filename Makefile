CXXFLAGS ?= -std=c++17 -Wall -Wextra -O2

.PHONY: all test clean
all: morse-code-translator

morse-code-translator: src/main.cpp $(wildcard src/*.h src/*.hpp)
	$(CXX) $(CXXFLAGS) src/main.cpp -o $@

test_bst: tests/test_bst.cpp $(wildcard src/*.h src/*.hpp)
	$(CXX) $(CXXFLAGS) -Isrc tests/test_bst.cpp -o $@

test: morse-code-translator test_bst
	set -e; ./test_bst; ./morse-code-translator | grep -q '[.][.][.] --- [.][.][.]'

clean:
	rm -f morse-code-translator test_bst
