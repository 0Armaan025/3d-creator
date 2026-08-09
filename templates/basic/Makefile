CXX = g++

CXXFLAGS = -std=c++17 -Wall -Wextra

INCLUDES = -Iinclude

LIBS = $(shell sdl2-config --cflags --libs) -lGL

TARGET = build/game

SOURCES = \
	src/main.cpp \
	src/glad.c


all:
	mkdir -p build
	$(CXX) $(CXXFLAGS) $(INCLUDES) $(SOURCES) $(LIBS) -o $(TARGET)


run: all
	./$(TARGET)


clean:
	rm -rf build
