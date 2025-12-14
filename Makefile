CXX = g++
CXXFLAGS = -Wall -std=c++14

TARGET = library_app
SRCS = main.cpp

# Requirement: Use makefile for compilation
all: $(TARGET)

$(TARGET): $(SRCS) Material.h Book.h Magazine.h
	$(CXX) $(CXXFLAGS) $(SRCS) -o $(TARGET)

clean:
	rm -f $(TARGET)
