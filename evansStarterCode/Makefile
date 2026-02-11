CXX = g++
CXXFLAGS = -std=c++2a -Wall -Wextra -g

all: test

test: test.cpp vec.hpp
	$(CXX) $(CXXFLAGS) test.cpp -o test

run: test
	./test

clean:
	rm -f test

.PHONY: all run clean