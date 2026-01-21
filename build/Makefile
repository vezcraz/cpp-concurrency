# Compiler and flags
CXX := g++
CXXFLAGS := -std=c++17 -Wall -Wextra -pthread -fsanitize=address -g
SRC_ROOT := ../chapter02-managing-threads
BUILD_DIR := .

# Find all cpp files in Chapter 2
SRCS := $(shell find $(SRC_ROOT) -name "*.cpp")

# Default target
.PHONY: help
help:
	@echo "Targets:"
	@echo "  make all              Build all Chapter 2 examples"
	@echo "  make file SRC=path    Build a single cpp file"
	@echo "  make clean            Remove all binaries"

# Build all examples
.PHONY: all
all:
	@for src in $(SRCS); do \
		exe=$$(basename $${src%.cpp}); \
		echo "🔨 Building $$src"; \
		$(CXX) $(CXXFLAGS) $$src -o $(BUILD_DIR)/$$exe || exit 1; \
	done
	@echo "✅ All Chapter 2 examples built"

# Build a single file
.PHONY: file
file:
ifndef SRC
	$(error Usage: make file SRC=../chapter02-managing-threads/01-hello-thread/main.cpp)
endif
	@exe=$$(basename $${SRC%.cpp}); \
	echo "🔨 Building $$SRC"; \
	$(CXX) $(CXXFLAGS) $(SRC) -o $(BUILD_DIR)/$$exe && \
	echo "✅ Built $(BUILD_DIR)/$$exe"

# Clean binaries
.PHONY: clean
clean:
	@find $(BUILD_DIR) -maxdepth 1 -type f -executable ! -name "Makefile" ! -name "*.md" -delete
	@echo "🧹 Build directory cleaned"
