CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -pedantic
SFML_LIBS = -lsfml-graphics -lsfml-window -lsfml-system

TARGET = mandelbrot
SOURCES = main.cpp ComplexPlane.cpp
OBJECTS = $(SOURCES:.cpp=.o)

all: $(TARGET)

$(TARGET): $(OBJECTS)
	$(CXX) $(OBJECTS) -o $(TARGET) $(SFML_LIBS)

%.o: %.cpp ComplexPlane.h
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -f $(OBJECTS) $(TARGET)

.PHONY: all clean
