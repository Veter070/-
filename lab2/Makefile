CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -pedantic
SOURCES = main.cpp static_sum.cpp

.PHONY: release scope-check clean

release: lab2

lab2: $(SOURCES) static_sum.h
	$(CXX) $(CXXFLAGS) -O2 -DNDEBUG $(SOURCES) -o $@

scope-check:
	$(CXX) $(CXXFLAGS) -DCHECK_SCOPE_ERROR -fsyntax-only main.cpp static_sum.cpp

clean:
	rm -f lab2
