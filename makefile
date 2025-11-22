# Compiler and flags
CXX = g++
CXXFLAGS = -std=c++11 -DLOCAL

# Target executable
TARGET = checker

# Source files
SRC = checker.cpp

all: $(TARGET)
	./$(TARGET)

$(TARGET): $(SRC)
	$(CXX) $(CXXFLAGS) -o $@ $^

clean:
	rm -f $(TARGET)

.PHONY: all clean
