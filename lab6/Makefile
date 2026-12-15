CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -pedantic
SOURCES = main.cpp BirthYearException.cpp

.PHONY: release clean

release: lab6

lab6: $(SOURCES) BirthYearException.h
	$(CXX) $(CXXFLAGS) -O2 -DNDEBUG $(SOURCES) -o $@

clean:
	rm -f lab6
