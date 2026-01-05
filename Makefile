# Makefile for JSON Serialization Library
# Compatible with GNU Make and MinGW

# Compiler settings
CC = gcc
CFLAGS = -Wall -Wextra -std=c99 -I include
LDFLAGS = 

# Directories
SRC_DIR = src
INC_DIR = include
EXAMPLE_DIR = examples
BUILD_DIR = build

# Source files
SOURCES = $(SRC_DIR)/meter_data.c $(SRC_DIR)/json_serializer.c
EXAMPLE_SRC = $(EXAMPLE_DIR)/demo_app.c

# Object files
OBJECTS = $(SOURCES:.c=.o)
EXAMPLE_OBJ = $(EXAMPLE_SRC:.c=.o)

# Target executable
TARGET = demo

# Default target
all: $(TARGET)

# Build executable
$(TARGET): $(OBJECTS) $(EXAMPLE_OBJ)
	$(CC) $(LDFLAGS) -o $@ $^
	@echo "Build successful! Run './$(TARGET)' or '$(TARGET).exe'"

# Compile source files
%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

# Clean build artifacts
clean:
	rm -f $(OBJECTS) $(EXAMPLE_OBJ) $(TARGET) $(TARGET).exe
	rm -f src/*.o examples/*.o
	@echo "Clean complete"

# Run the demo
run: $(TARGET)
	./$(TARGET)

# Help
help:
	@echo "Available targets:"
	@echo "  all     - Build the demo application (default)"
	@echo "  clean   - Remove build artifacts"
	@echo "  run     - Build and run the demo"
	@echo "  help    - Show this help message"

.PHONY: all clean run help
