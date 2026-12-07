BUILD_DIR := build
C_FILE := log.c
C_FLAGS := -Wextra -Wall
C_INCLUDE := -Iinclude

BIN_NAME := log
DEST_FILE := $(BUILD_DIR)/$(BIN_NAME)
CC := cc

main: $(BUILD_DIR)
	$(CC) -o $(DEST_FILE) $(C_FILE) $(C_FLAGS) $(C_INCLUDE)

$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)
