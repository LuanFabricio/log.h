BUILD_DIR := build
C_FILE := log.c
C_FLAGS := -Wextra -Wall

BIN_NAME := log
DEST_FILE := $(BUILD_DIR)/$(BIN_NAME)
CC := cc

main: $(BUILD_DIR)
	$(CC) -o $(DEST_FILE) $(C_FILE) $(C_FLAGS)

$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)
