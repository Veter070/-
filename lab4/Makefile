CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -pedantic
SOURCES = main.cpp Weapon.cpp Characteristic.cpp MyMath.cpp
HEADERS = Weapon.h Characteristic.h MyMath.h

.PHONY: release clean

release: lab4

lab4: $(SOURCES) $(HEADERS)
	$(CXX) $(CXXFLAGS) -O2 -DNDEBUG $(SOURCES) -o $@

clean:
	rm -f lab4
