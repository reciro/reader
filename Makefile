CC = gcc
CFLAGS = -g -Wall -Wextra
OUTPUT = binary/reader
OUTPUT_ARGS1 = src
OUTPUT_ARGS2 = doi
TEST_BINARY_OUTPUT = binary/test_reader
MAIN = src/main.c
FILE = src/hash.c src/watch.c
TEST_FILE = tests/test_sha256.c $(FILE)
INCLUDES = src

all: main

main: $(MAIN) $(FILE)
	$(CC) $(MAIN) $(FILE) $(CFLAGS) -o $(OUTPUT) -I $(INCLUDES)

run: main
	$(OUTPUT)

run-test:
	$(CC) $(TEST_FILE)  $(CFLAGS) -o $(TEST_BINARY_OUTPUT) -I $(INCLUDES)
	$(TEST_BINARY_OUTPUT)

clean:
	rm $(OUTPUT)
	rm $(TEST_BINARY_OUTPUT)

.PHONY: main run run-test clean
