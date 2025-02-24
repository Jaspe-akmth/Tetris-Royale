# Compiler
CXX = g++

# Compiler flags
CXXFLAGS = -Wall -Wextra -pedantic -std=c++2b -pg -g

# Linker flags
LDFLAGS = -L./lib  -static -lmenuw -lformw -lncursesw -ltinfo -lsqlite3

# Directories
BUILD_DIR = ./build
OBJ_DIR = $(BUILD_DIR)/obj
BIN_DIR = $(BUILD_DIR)/bin
SRCS_DIR = ./src/client

# Source files (wildcard to find all .cpp files in src/)
SRCS = $(wildcard $(SRCS_DIR)/*.cpp)
# Object files (convert .cpp to .o, placing them in the OBJ_DIR directory)
OBJS = $(SRCS:$(SRCS_DIR)/%.cpp=$(OBJ_DIR)/%.o)

# Executable name
TARGET = $(BIN_DIR)/main


# Default target 
all: $(TARGET)

# Create object/exe directory if they doesn't exist (@ == silenced the line)
$(OBJ_DIR):
	@mkdir -p $(OBJ_DIR) 
$(BIN_DIR):
	@mkdir -p $(BIN_DIR)

# Build the executable from object files
$(TARGET): $(OBJS) | $(BIN_DIR)
	$(CXX) $(OBJS) -o $(TARGET) $(LDFLAGS)

# Rule to compile .cpp files into .o files in the OBJDIR
$(OBJ_DIR)/%.o: $(SRCS_DIR)/%.cpp | $(OBJ_DIR)
	$(CXX) $(CXXFLAGS) -c $< -o $@

.PHONY: clean print all $(TARGET)

# Clean up Build directory
clean:
	rm -r $(BUILD_DIR)

# Debugging info
print:
	@echo "Sources:"
	@for src in $(SRCS); do echo "\t$$src"; done
	@echo "Objects:"
	@for obj in $(OBJS); do echo "\t$$obj"; done
	@echo "Executable:"
	@echo "\t$(TARGET)"
