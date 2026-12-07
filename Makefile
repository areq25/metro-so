CXX = g++
CXXFLAGS = -Wall -Wextra -std=c++17
PROGS = main zawiadowca kasa maszynista pasazer

all: $(addprefix bin/,$(PROGS))

bin/%: src/%.cpp
	mkdir -p bin
	$(CXX) $(CXXFLAGS) $< -o $@

clean:
	rm -rf bin