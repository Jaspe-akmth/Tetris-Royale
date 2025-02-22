# Compiler
CXX = g++

# Compiler flags
CXXFLAGS = -Wall -Wextra -pedantic -std=c++2b -pg -g
# Linker flags
LDFLAGS = -L./lib  -lmenuw -lformw -lncursesw -ltinfo -pg -lsqlite3 -lsfml-network -lsfml-graphics -lsfml-window -lsfml-system

# Directories
BUILD_DIR = ./build
OBJ_DIR = $(BUILD_DIR)/obj
BIN_DIR = $(BUILD_DIR)/bin
SRCS_DIR = ./src/client
SERV_DIR = ./src/server
# Source files (wildcard to find all .cpp files in src/)
SRCS = $(wildcard $(SRCS_DIR)/*.cpp)
SRCS_SERVER = $(wildcard $(SERV_DIR)/*.cpp)
# Object files (convert .cpp to .o, placing them in the OBJ_DIR directory)
OBJSCLIENT = $(SRCS:$(SRCS_DIR)/%.cpp=$(OBJ_DIR)/%.o)
OBJSSERVER = $(SRCS_SERVER:$(SERV_DIR)/%.cpp=$(OBJ_DIR)/%.o)
# Executable name client 
TARGET = $(BIN_DIR)/client
#Executable name server
TARGET2 = $(BIN_DIR)/server

# Default target 
all: $(TARGET) $(TARGET2)

# Create object/exe directory if they doesn't exist (@ == silenced the line)
$(OBJ_DIR):
	@mkdir -p $(OBJ_DIR) 
$(BIN_DIR):
	@mkdir -p $(BIN_DIR)

# Build the executable client from object files
$(TARGET): $(OBJSCLIENT) | $(BIN_DIR)
	$(CXX) $(OBJSCLIENT) -o $(TARGET) $(LDFLAGS) 
# Build the executable server from object files
$(TARGET2): $(OBJSSERVER) | $(BIN_DIR)
	$(CXX) $(OBJSSERVER) -o $(TARGET2) $(LDFLAGS)

# Rule to compile .cpp files into .o files in the OBJDIR
$(OBJ_DIR)/%.o: $(SRCS_DIR)/%.cpp | $(OBJ_DIR)
	$(CXX) $(CXXFLAGS) -c $< -o $@

$(OBJ_DIR)/%.o: $(SERV_DIR)/%.cpp | $(OBJ_DIR)
	$(CXX) $(CXXFLAGS) -c $< -o $@

.PHONY: clean print all 

# Clean up Build directory
clean:
	rm -r $(BUILD_DIR)

# Debugging info
print:
	@echo "Sources:"
	@for src in $(SRCS); do echo "\t$$src"; done
	@echo "Objects:"
	@for obj in $(OBJSCLIENT); do echo "\t$$obj"; done
	@echo "Executable:"
	@echo "\t$(TARGET)"
