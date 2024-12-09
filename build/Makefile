# Compiler
CXX = g++

# Compiler flags
CXXFLAGS = -Wall -Wextra -pedantic -std=c++23

# Linker flags
LDFLAGS = -L./lib -lmenuw -lformw -lncursesw

# Source files (wildcard to find all .cpp files in src/)
SRCS = $(wildcard ../src/*.cpp)

# Object files (convert .cpp to .o, placing them in the ../build/obj directory)
OBJS = $(SRCS:../src/%.cpp=../build/obj/%.o)

# Executable name
EXEC = test

# Directories
OBJDIR = ../build/obj

# Default target
all: $(EXEC)

# Create object directory if it doesn't exist
$(OBJDIR):
	mkdir -p $(OBJDIR)

# Build the executable from object files
$(EXEC): $(OBJS)
	$(CXX) $(OBJS) -o $(EXEC) $(LDFLAGS)

# Rule to compile .cpp files into .o files in the OBJDIR
../build/obj/%.o: ../src/%.cpp | $(OBJDIR)
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Clean up compiled files
clean:
	rm -f $(OBJS) $(EXEC)
	make

# Debugging info (optional)
print:
	@echo "Sources: $(SRCS)"
	@echo "Objects: $(OBJS)"
	@echo "Executable: $(EXEC)"
