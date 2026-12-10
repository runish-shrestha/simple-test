# Compiler
CC = clang
CFLAGS = -std=c23 -Wall -Werror -Iinclude -g -O0 -fsanitize=address

# Directories
SRC = src
TEST_SRC = test
BUILD = build

# Files
SRC_FILES = $(shell find $(SRC) -name "*.c")
TEST_FILES = $(shell find $(TEST_SRC) -name "*.c")

OBJ_FILES = $(SRC_FILES:%.c=$(BUILD)/%.o)
TEST_BINS = $(TEST_FILES:%.c=$(BUILD)/%)

.PHONY: build test clean

build: $(TEST_BINS)

# link: one executable per test file
$(TEST_BINS): %: %.o $(OBJ_FILES)
	@$(CC) $(CFLAGS) $^ -o $@

# compile: works for both src/ and test/
$(BUILD)/%.o: %.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

# run every test, stopping at the first failure
test: $(TEST_BINS)
	@for t in $^; do echo "== $$t"; ./$$t || exit 1; done

clean:
	rm -rf $(BUILD)
