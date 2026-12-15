CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -pedantic

.PHONY: release pointer-check clean

release: lab3

lab3: main.cpp
	$(CXX) $(CXXFLAGS) -O2 -DNDEBUG main.cpp -o $@

pointer-check:
	$(CXX) $(CXXFLAGS) -DCHECK_CONST_POINTER_ERROR -fsyntax-only main.cpp

clean:
	rm -f lab3
