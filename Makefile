CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -O2 -Iinclude
LDFLAGS =

SRC = $(wildcard src/*.cpp)
OBJ = $(SRC:.cpp=.o)
EXEC = scheduler_sim

.PHONY: build debug test clean install

build: $(EXEC)

$(EXEC): $(OBJ)
	$(CXX) $(CXXFLAGS) -o $(EXEC) $(OBJ) $(LDFLAGS)

debug: CXXFLAGS = -std=c++17 -Wall -Wextra -g -Iinclude
debug: clean $(EXEC)

test: build
	./scripts/run_all_tests.sh

clean:
	rm -f src/*.o $(EXEC)

install: build
	mkdir -p bin
	cp $(EXEC) bin/
