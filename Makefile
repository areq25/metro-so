CXX = g++
CXXFLAGS = -Wall -Wextra -std=c++17
PROGS = main zawiadowca kasa maszynista pasazer
COMMON = src/logger.cpp

all: $(addprefix bin/,$(PROGS))

bin/%: src/%.cpp $(COMMON) src/logger.h
	mkdir -p bin
	$(CXX) $(CXXFLAGS) $< $(COMMON) -o $@

clean:
	rm -rf bin