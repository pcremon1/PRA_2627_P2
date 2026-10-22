CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -pedantic -g
HEADERS = $(wildcard *.h)
TESTS = $(patsubst %.cpp,bin/%,$(wildcard test*.cpp))
.PHONY: all test clean
all: $(TESTS)
bin/%: %.cpp $(HEADERS)
	mkdir -p bin
	$(CXX) $(CXXFLAGS) -o $@ $<
test: all
	@set -e; for test in $(TESTS); do echo "=== $$test ==="; ./$$test; done
clean:
	rm -f *.o *.gch *.pch
	rm -rf bin
