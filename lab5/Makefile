CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -pedantic
SOURCES = main.cpp Weapon.cpp OrdinaryWeapon.cpp MagicWeapon.cpp SingleUseWeapon.cpp Characteristic.cpp
HEADERS = Weapon.h OrdinaryWeapon.h MagicWeapon.h SingleUseWeapon.h Characteristic.h Player.h WeaponHands.h

.PHONY: release abstract-check clean

release: lab5

lab5: $(SOURCES) $(HEADERS)
	$(CXX) $(CXXFLAGS) -O2 -DNDEBUG $(SOURCES) -o $@

abstract-check:
	$(CXX) $(CXXFLAGS) -DCHECK_ABSTRACT_ERROR -fsyntax-only main.cpp

clean:
	rm -f lab5
