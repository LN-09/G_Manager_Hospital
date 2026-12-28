CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -pedantic -Iinclude
SRC = $(wildcard src/*/*.cpp)
HEADERS = $(wildcard include/*/*.h)
OBJECTS = $(patsubst src/%.cpp,build/%.o,$(SRC))

.PHONY: all test clean
all: build/hospital

build/%.o: src/%.cpp $(HEADERS)
	mkdir -p $(@D)
	$(CXX) $(CXXFLAGS) -c $< -o $@

build/hospital: src/main.cpp $(OBJECTS)
	$(CXX) $(CXXFLAGS) $^ -o $@

build/unit: tests/unit/ClinicTests.cpp $(OBJECTS)
	$(CXX) $(CXXFLAGS) $^ -o $@

build/integration: tests/integration/ClinicFlow.cpp $(OBJECTS)
	$(CXX) $(CXXFLAGS) $^ -o $@

test: build/unit build/integration
	./build/unit
	./build/integration

clean:
	rm -f $(OBJECTS) build/hospital build/unit build/integration
