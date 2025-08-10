
# Compiler
CXX = g++

# Compiler flags (C++17 standard + raylib includes)
CXXFLAGS = -std=c++17 `pkg-config --cflags raylib`

# Linker flags (raylib libs and dependencies)
LDFLAGS = `pkg-config --libs raylib`

# Target executable name
TARGET = app

# Source files
SRCS = main.cpp

# Default rule to build the app
$(TARGET): $(SRCS)
	$(CXX) $(CXXFLAGS) $(SRCS) $(LDFLAGS) -o $(TARGET)

# Clean build artifacts
.PHONY: clean
clean:
	rm -f $(TARGET)
