CXX = g++
CXXFLAGS = -std=c++20 -Wall -Wextra -pedantic

main: main.cpp ui.cpp vault.cpp ui.hpp vault.hpp
	$(CXX) $(CXXFLAGS) main.cpp ui.cpp vault.cpp -o $@

run: main
	./main

clean:
	rm -f main

.PHONY: run clean
