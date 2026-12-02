CXX      ?= g++
CXXFLAGS ?= -std=c++17 -pedantic -Wall -Wextra -O3
TARGET   := main
HEADERS  := $(wildcard ../../helpers/*.hh)

.PHONY: all example input clean
.DELETE_ON_ERROR:

all: $(TARGET)

$(TARGET): main.cpp $(HEADERS)
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) main.cpp -o $@ $(LDFLAGS)

example: $(TARGET)
	@test -f example.dat || { echo "example.dat is missing" >&2; exit 1; }
	./$(TARGET) example.dat

input: $(TARGET)
	@test -f input.dat || { echo "input.dat is missing" >&2; exit 1; }
	./$(TARGET) input.dat

clean:
	rm -f $(TARGET)
