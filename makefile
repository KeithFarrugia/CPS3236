# --------------------------- Compiler and flags
CXX := mpicxx
CXXFLAGS := -std=c++17 -O3 -DNDEBUG -fopenmp
LDFLAGS := -lmpi -fopenmp

# --------------------------- Directories
SRC_DIR := src
BUILD_DIR := build
OBJ_DIR := $(BUILD_DIR)/src

# --------------------------- Source files and objects
SRCS := main.cpp \
        $(SRC_DIR)/grid.cpp \
        $(SRC_DIR)/vec2.cpp \
        $(SRC_DIR)/boids.cpp \
        $(SRC_DIR)/boids_simulator.cpp \
        $(SRC_DIR)/boids_simulator_mpi.cpp

OBJS := $(SRCS:$(SRC_DIR)/%.cpp=$(OBJ_DIR)/%.o)

# --------------------------- Target executable
TARGET := $(BUILD_DIR)/Boids

# --------------------------- Default target: build the executable
all: $(TARGET)

# --------------------------- Rule to build the executable
$(TARGET): $(OBJS)
	$(CXX) $(OBJS) -o $@ $(LDFLAGS)

# --------------------------- Rule to compile .cpp files into .o files
$(OBJ_DIR)/%.o: $(SRC_DIR)/%.cpp | $(OBJ_DIR)
	$(CXX) $(CXXFLAGS) -c $< -o $@

# --------------------------- Rule to create build directories
$(OBJ_DIR):
	@mkdir -p $@

$(BUILD_DIR):
	@mkdir -p $@

# --------------------------- Clean up build directory
clean:
	@rm -rf $(BUILD_DIR)

# --------------------------- Phony Targets
.PHONY: all clean
