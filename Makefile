# Compiler
CXX = g++

# Compiler flags
CXXFLAGS = -Wall -Wextra -pedantic -std=c++2b #-pg -g
# Linker flags
LDFLAGS = -L./lib  -lmenuw -lformw -lncursesw -ltinfo -lsqlite3 -lsfml-network -lsfml-graphics -lsfml-window -lsfml-system #-static -pg

# Directories
BUILD_DIR = ./build
OBJ_DIR = $(BUILD_DIR)/obj
BIN_DIR = $(BUILD_DIR)/bin
CLIENT_DIR = ./src/client
SERV_DIR = ./src/server
# Source files (wildcard to find all .cpp files in src/)
SRCS_CLIENT = $(wildcard $(CLIENT_DIR)/*.cpp)
SRCS_SERVER = $(wildcard $(SERV_DIR)/*.cpp)
# Object files (convert .cpp to .o, placing them in the OBJ_DIR directory)
OBJS_CLIENT = $(SRCS_CLIENT:$(CLIENT_DIR)/%.cpp=$(OBJ_DIR)/%.o)
OBJS_SERVER = $(SRCS_SERVER:$(SERV_DIR)/%.cpp=$(OBJ_DIR)/%.o)
# Executable name client 
TARGET_CLIENT = $(BIN_DIR)/client
#Executable name server
TARGET_SERVER = $(BIN_DIR)/server

# Default target 
all: $(TARGET_CLIENT) $(TARGET_SERVER) bash


bash: test launch

test: $(BIN_DIR)
	touch $(BIN_DIR)/test
	chmod 777 $(BIN_DIR)/test
	@echo "#!/bin/bash" > $(BIN_DIR)/test
	@echo 'gnome-terminal --full-screen -- "$(TARGET_SERVER)"'>> $(BIN_DIR)/test
	@echo 'gnome-terminal -- "$(TARGET_CLIENT)"'>> $(BIN_DIR)/test
	@echo 'gnome-terminal -- "$(TARGET_CLIENT)"'>> $(BIN_DIR)/test

launch: $(BIN_DIR)
	touch $(BIN_DIR)/launch
	chmod 777 $(BIN_DIR)/launch
	@echo "#!/bin/bash" > $(BIN_DIR)/launch
	@echo '# Maximize the terminal window (for GNOME Terminal)' >> $(BIN_DIR)/launch
	@echo 'gnome-terminal --full-screen -- "$(TARGET_CLIENT)"' >> $(BIN_DIR)/launch

# Create object/exe directory if they doesn't exist (@ == silenced the line)
$(OBJ_DIR):
	@mkdir -p $(OBJ_DIR) 
$(BIN_DIR):
	@mkdir -p $(BIN_DIR)

# Build the executable client from object files
$(TARGET_CLIENT): $(OBJS_CLIENT) | $(BIN_DIR)
	$(CXX) $(OBJS_CLIENT) -o $(TARGET_CLIENT) $(LDFLAGS) 
# Build the executable server from object files
$(TARGET_SERVER): $(OBJS_SERVER) | $(BIN_DIR)
	$(CXX) $(OBJS_SERVER) -o $(TARGET_SERVER) $(LDFLAGS)

# Rule to compile .cpp files into .o files in the OBJDIR
$(OBJ_DIR)/%.o: $(CLIENT_DIR)/%.cpp | $(OBJ_DIR)
	$(CXX) $(CXXFLAGS) -c $< -o $@

$(OBJ_DIR)/%.o: $(SERV_DIR)/%.cpp | $(OBJ_DIR)
	$(CXX) $(CXXFLAGS) -c $< -o $@

.PHONY: clean print all 

# Clean up Build directory
clean:
	rm -r $(BUILD_DIR)

# Debugging info
print:
	@echo "Client Sources:"
	@for src in $(SRCS_CLIENT); do echo "\t$$src"; done
	@echo "Client Sources:"
	@for src in $(SRCS_SERVER); do echo "\t$$src"; done
	@echo "Client Objects:"
	@for obj in $(OBJS_CLIENT); do echo "\t$$obj"; done
	@echo "Server Objects:"
	@for obj in $(OBJS_SERVER); do echo "\t$$obj"; done
	@echo "Client Executable:"
	@echo "\t$(TARGET_CLIENT)"
	@echo "Server Executable:"
	@echo "\t$(TARGET_SERVER)"
