CXX      ?= g++
CXXFLAGS ?= -std=c++17 -O2 -Wall -Wextra -Iinclude
LIB_SRC  := src/Product.cpp src/Inventory.cpp src/Cart.cpp
LIB_OBJ  := $(patsubst src/%.cpp,build/%.o,$(LIB_SRC))

all: build/supermarket build/tests

build/%.o: src/%.cpp | build
	$(CXX) $(CXXFLAGS) -c $< -o $@

build/supermarket: build/main.o $(LIB_OBJ) | build
	$(CXX) $(CXXFLAGS) $^ -o $@

build/tests: tests/test_core.cpp $(LIB_OBJ) | build
	$(CXX) $(CXXFLAGS) $^ -o $@

build:
	mkdir -p build

test: build/tests
	./build/tests

run: build/supermarket
	./build/supermarket

clean:
	rm -rf build

.PHONY: all test run clean
