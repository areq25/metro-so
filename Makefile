CXX = g++
CXXFLAGS = -Wall -Wextra -std=c++17
PROGS = main zawiadowca kasa maszynista pasazer
COMMON = src/logger.cpp src/blad.cpp src/parametry.cpp src/ipc.cpp

all: $(addprefix bin/,$(PROGS))

bin/%: src/%.cpp $(COMMON) $(wildcard src/*.h)
	mkdir -p bin
	$(CXX) $(CXXFLAGS) $< $(COMMON) -o $@

clean:
	rm -rf bin