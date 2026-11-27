CXX      = g++
CXXFLAGS = -Wall -Wextra -std=c++17 -O2
SRC      = src/main.cpp src/grid.cpp src/pathfinding.cpp
HDR      = src/grid.hpp src/pathfinding.hpp
BIN      = pathfinder

all: $(BIN)

$(BIN): $(SRC) $(HDR)
	$(CXX) $(CXXFLAGS) -o $@ $(SRC)

run: $(BIN)
	./$(BIN)

test: tests/test_pathfinding.cpp src/grid.cpp src/pathfinding.cpp $(HDR)
	$(CXX) $(CXXFLAGS) -Isrc -o test_runner tests/test_pathfinding.cpp src/grid.cpp src/pathfinding.cpp
	./test_runner

clean:
	rm -f $(BIN) test_runner

.PHONY: all run test clean
