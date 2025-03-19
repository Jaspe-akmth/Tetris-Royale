# Compiler
CXX = g++

# Compiler flags
CXXFLAGS = -Wall -Wextra -pedantic -std=c++2b -Ilib #-v #-g -pg
# Linker flags
LDFLAGS = -L./lib  -lmenuw -lformw -lncursesw -ltinfo -lsqlite3 -lsfml-network -lsfml-graphics -lsfml-window -lsfml-system #-v -Wl,-t #-static -pg

# Directories
BUILD_DIR = ./build
OBJ_DIR = $(BUILD_DIR)/obj
BIN_DIR = $(BUILD_DIR)/bin
LOG_DIR = $(BUILD_DIR)/log

SRCS_DIR = ./src
CLIENT_DIR = $(SRCS_DIR)/client
SERV_DIR = $(SRCS_DIR)/server
COM_DIR = $(SRCS_DIR)/common

INCLUDE_DIR = ./include

# Source files (wildcard to find all .cpp files in src/)
SRCS_CLIENT = $(wildcard $(CLIENT_DIR)/*.cpp)
SRCS_SERVER = $(wildcard $(SERV_DIR)/*.cpp)
SRCS_COM = $(wildcard $(COM_DIR)/*.cpp)

# Object files (convert .cpp to .o, placing them in the OBJ_DIR directory)
OBJS_CLIENT = $(SRCS_CLIENT:$(CLIENT_DIR)/%.cpp=$(OBJ_DIR)/%.o)
OBJS_SERVER = $(SRCS_SERVER:$(SERV_DIR)/%.cpp=$(OBJ_DIR)/%.o)
OBJS_COM = $(SRCS_COM:$(COM_DIR)/%.cpp=$(OBJ_DIR)/%.o)

# Executable name client 
TARGET_CLIENT = $(BIN_DIR)/client
# Executable name server
TARGET_SERVER = $(BIN_DIR)/server

# Default target 
all: $(TARGET_CLIENT) $(TARGET_SERVER) bash

bash: test launch

test: $(BIN_DIR)
	touch $(BIN_DIR)/test
	chmod 777 $(BIN_DIR)/test
	@echo "#!/bin/bash" > $(BIN_DIR)/test
	@echo 'gnome-terminal --full-screen -- "$(TARGET_SERVER)"'>> $(BIN_DIR)/test
	@echo 'gnome-terminal -- "$(TARGET_CLIENT)" $$@'>> $(BIN_DIR)/test
	@echo 'gnome-terminal -- "$(TARGET_CLIENT)" $$@'>> $(BIN_DIR)/test

launch: $(BIN_DIR)
	touch $(BIN_DIR)/launch
	chmod 777 $(BIN_DIR)/launch
	@echo "#!/bin/bash" > $(BIN_DIR)/launch
	@echo 'gnome-terminal --full-screen -- "$(TARGET_CLIENT)" $$@' >> $(BIN_DIR)/launch

# Create object/exe directory if they don't exist (@ == silenced the line)
$(OBJ_DIR):
	@mkdir -p $(OBJ_DIR) 
$(BIN_DIR):
	@mkdir -p $(BIN_DIR)
$(LOG_DIR):
	@mkdir -p $(LOG_DIR)

# Build the executable client from object files
$(TARGET_CLIENT): $(OBJS_CLIENT) $(OBJS_COM) | $(BIN_DIR) $(LOG_DIR)
	@echo "Linking $(TARGET_CLIENT)"
	$(CXX) $(OBJS_CLIENT) $(OBJS_COM) -o $(TARGET_CLIENT) $(LDFLAGS) 

# Build the executable server from object files
$(TARGET_SERVER): $(OBJS_SERVER) $(OBJS_COM) | $(BIN_DIR) $(LOG_DIR)
	@echo "Linking $(TARGET_SERVER)"
	$(CXX) $(OBJS_SERVER) $(OBJS_COM) -o $(TARGET_SERVER) $(LDFLAGS)

# Rule to compile .cpp files into .o files in the OBJDIR
$(OBJ_DIR)/%.o: $(CLIENT_DIR)/%.cpp | $(OBJ_DIR)
	@echo "Compiling for Client : $@"
	$(CXX) $(CXXFLAGS) -I$(INCLUDE_DIR) -c $< -o $@

$(OBJ_DIR)/%.o: $(SERV_DIR)/%.cpp | $(OBJ_DIR)
	@echo "Compiling for Server : $@"
	$(CXX) $(CXXFLAGS) -I$(INCLUDE_DIR) -c $< -o $@

$(OBJ_DIR)/%.o: $(COM_DIR)/%.cpp | $(OBJ_DIR)
	@echo "Compiling for Commun : $@"
	$(CXX) $(CXXFLAGS) -I$(INCLUDE_DIR) -c $< -o $@

.PHONY: clean print all resetLog

resetLog:
	rm log_*

# Clean up Build directory
clean:
	rm -r $(BUILD_DIR)

# Debugging info
print:
    @echo "Client Sources:"
	@for src in $(SRCS_CLIENT); do echo "\t$$src"; done
	@echo "Server Sources:"
	@for src in $(SRCS_SERVER); do echo "\t$$src"; done
	@echo "Common Sources:"
	@for src in $(SRCS_COM); do echo "\t$$src"; done
	@echo "Client Objects:"
	@for obj in $(OBJS_CLIENT); do echo "\t$$obj"; done
	@echo "Server Objects:"
	@for obj in $(OBJS_SERVER); do echo "\t$$obj"; done
	@echo "Common Objects:"
	@for obj in $(OBJS_COM); do echo "\t$$obj"; done
	@echo "Client Executable:"
	@echo "\t$(TARGET_CLIENT)"
	@echo "Server Executable:"
	@echo "\t$(TARGET_SERVER)"
