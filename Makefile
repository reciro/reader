CC = gcc
CFLAGS = -g -Wall -Wextra
OUTPUT = binary/reader
OUTPUT_ARGS1 = src
OUTPUT_ARGS2 = doi
TEST_BINARY_OUTPUT = binary/test_reader
FILE = src/main.c src/hash.c
TEST_FILE = tests/test_sha256.c src/hash.c
INCLUDES = src

all: main

main: $(FILE)
	$(CC) $(FILE) $(CFLAGS) -o $(OUTPUT) -I $(INCLUDES)

run: main
	$(OUTPUT)

test-run:
	$(OUTPUT) $(OUTPUT_ARGS1)
	$(OUTPUT) $(OUTPUT_ARGS2)

run-test:
	$(CC) $(TEST_FILE)  $(CFLAGS) -o $(TEST_BINARY_OUTPUT) -I $(INCLUDES)
	$(TEST_BINARY_OUTPUT)


clean:
	rm $(OUTPUT)
	rm $(TEST_BINARY_OUTPUT)

.PHONY: main run test-run run-test clean
