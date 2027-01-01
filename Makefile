CXX = clang++
CXXFLAGS = -std=c++17 -Wall -Wextra -MMD -MP
INCLUDES = -Isrc/editor -Isrc/input -Isrc/rendering -Isrc/tools -Isrc/toolbar -Isrc/tracker -Isrc/CLI
LDFLAGS = -lreadline

SOURCES = $(shell find src -name '*.cpp')
TARGET = build/ascii-dle
DEPS = build/dependencies.d

all: $(TARGET)

$(TARGET): $(SOURCES)
	mkdir -p build
	$(CXX) $(CXXFLAGS) $(INCLUDES) -MF $(DEPS) $(SOURCES) -o $(TARGET) $(LDFLAGS)

-include $(DEPS)

run: all
	./$(TARGET)

install: all
	sudo mkdir -p /usr/local/bin
	sudo ln -sf "$(CURDIR)/$(TARGET)" /usr/local/bin/ascii-dle

clean:
	rm -rf build

.PHONY: all run install clean