CXX = clang++
CXXFLAGS = -std=c++17 -Wall -Wextra
INCLUDES = -Isrc/editor -Isrc/input -Isrc/rendering -Isrc/tools -Isrc/toolbar

SOURCES = $(shell find src -name '*.cpp')
TARGET = build/fartlington

all: $(TARGET)

$(TARGET): $(SOURCES)
	mkdir -p build
	$(CXX) $(CXXFLAGS) $(INCLUDES) $(SOURCES) -o $(TARGET)

run: all
	./$(TARGET)

clean:
	rm -rf build

.PHONY: all run clean
