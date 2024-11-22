# Compiler
CXX = g++

# Compiler flags
CXXFLAGS = -Wall -std=c++11

# Linker flags
LDFLAGS = -lncurses

# Source files
SRCS = main.cpp Grid.cpp Cell.cpp Point.cpp Tetriminos.cpp
# Object files
OBJS = $(SRCS:.cpp=.o)

# Executable
EXEC = test

# Build the executable
all: $(EXEC)

$(EXEC): $(OBJS)
	$(CXX) $(OBJS) -o $(EXEC) $(LDFLAGS)

# Compile source files into object files
%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Clean up
clean:
	rm -f $(OBJS) $(EXEC)