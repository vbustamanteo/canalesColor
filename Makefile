# Makefile alternativo para compilar directamente con g++ y pkg-config
CXX      := g++
CXXFLAGS := -std=c++17 -Wall -Wextra -O2 $(shell pkg-config --cflags opencv4)
LDFLAGS  := $(shell pkg-config --libs opencv4)

TARGET   := build/canales_color
SRC      := src/main.cpp

.PHONY: all run run-sin-ventana clean

all: $(TARGET)

$(TARGET): $(SRC)
	@mkdir -p build
	$(CXX) $(CXXFLAGS) $(SRC) -o $(TARGET) $(LDFLAGS)

run: $(TARGET)
	./$(TARGET)

run-sin-ventana: $(TARGET)
	./$(TARGET) --sin-ventana

clean:
	rm -rf build
