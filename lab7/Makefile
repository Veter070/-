CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -pedantic
SOURCES = main.cpp Settings.cpp

.PHONY: release clean

release: lab7

lab7: $(SOURCES) Settings.h
	$(CXX) $(CXXFLAGS) -O2 -DNDEBUG $(SOURCES) -o $@

clean:
	rm -f lab7
