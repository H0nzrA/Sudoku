# =====================
#		VARIABLES	
# =====================

# Compiler settings
CXX = g++
CXX_FLAGS = -g -Wall -Wextra -Werror
SDL_FLAGS = `sdl2-config --cflags --libs` -lSDL2_ttf

# Directories
SRC_DIR = src
INC_DIR = inc
BUILD_DIR = build
BIN_DIR = $(BUILD_DIR)/bin
OBJ_DIR = $(BUILD_DIR)/obj

# Files
SOURCES = $(shell find $(SRC_DIR) -name '*.cpp' -type f)
OBJECTS := $(SOURCES:$(SRC_DIR)/%.cpp=$(OBJ_DIR)/%.o)
TARGET = $(BIN_DIR)/sudoku.exe

# =======================
#		MAIN TARGETS		
# =======================

# default pattern (compile binary)
all : $(TARGET)

# Build the executable
$(TARGET) : $(OBJECTS) | $(BIN_DIR)
	$(CXX) $(CXX_FLAGS) $(OBJECTS) -o $@ $(SDL_FLAGS)
	@echo "Build complete: $@"

# Build objects files
$(OBJ_DIR)/%.o : $(SRC_DIR)/%.cpp	
	@mkdir -p $(dir $@)
	$(CXX) $(CXX_FLAGS) -I $(INC_DIR) -c $< -o $@ $(SDL_FLAG)
	@echo "Compiled : $<"

# ==========================
#		BUILD DIRECTORY		
# ==========================

$(BUILD_DIR):
	mkdir -p $@

$(BIN_DIR):
	mkdir -p $@

# ==================
#		UTILS
# ==================

# Remove object and binary files
clean : 
	rm -rf $(BUILD_DIR)
	@echo "Build directories removed"

# Clean and rebuild everything
rebuild : clean all

# Run project
run : $(TARGET)
	@echo "=================================================="
	./$(TARGET)

frun : rebuild run

# Avoid misunderstanding with file name
.PHONY : clean all rebuild run