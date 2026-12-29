
CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -pedantic -Iinclude -Isrc

# Tim tat ca file .cpp trong cac thu muc con cua src
SRC = $(wildcard src/*/*.cpp)

# Tim cac file header
HEADERS = $(wildcard src/*/*.h)

# Chuyen cac file .cpp thanh file .o trong build
OBJECTS = $(patsubst src/%.cpp,build/%.o,$(SRC))

.PHONY: all run clean rebuild

# Mac dinh: bien dich chuong trinh
all: build/Main.exe

# Tao file object
build/%.o: src/%.cpp $(HEADERS)
	if not exist "$(@D)" mkdir "$(@D)"
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Link cac file object thanh chuong trinh
build/Main.exe: src/main.cpp $(OBJECTS)
	if not exist "build" mkdir "build"
	$(CXX) $(CXXFLAGS) $^ -o $@

# Bien dich va chay chuong trinh
run: build/Main.exe
	.\build\Main.exe

# Xoa toan bo file da bien dich
clean:
	if exist "build" rmdir /s /q "build"

# Xoa ban cu va bien dich lai
rebuild: clean all
