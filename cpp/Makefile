CXX      := g++
CXXFLAGS := -std=c++20 -Wall -Wextra -g -Isrc -pipe

ifeq ($(OS),Windows_NT)
    TARGET  := build/app.exe
    LDFLAGS := -static-libgcc -static-libstdc++
else
    TARGET  := build/app
    LDFLAGS :=
endif

SRCS := $(shell find src -name '*.cpp' 2>/dev/null)
OBJS := $(patsubst src/%.cpp,build/%.o,$(SRCS))

.PHONY: all run clean

all: $(TARGET)

$(TARGET): $(OBJS)
	@mkdir -p $(dir $(TARGET))
	$(CXX) $(CXXFLAGS) $(OBJS) -o $(TARGET) $(LDFLAGS)

build/%.o: src/%.cpp
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) -c $< -o $@

run: $(TARGET)
	./$(TARGET)

clean:
	rm -rf build