CC = gcc
CFLAGS = -g -Wall -Wextra
OUTPUT = binary/reader
OUTPUT_ARGS = src/hash.c src/hash.h
BINARY_OUTPUT = binary/test_reader
FILE = src/main.c src/hash.c
TEST_FILE = tests/test_sha256.c src/hash.c
INCLUDES = src

all: main

main: $(FILE)
	$(CC) $(FILE) $(CFLAGS) -o $(OUTPUT) -I $(INCLUDES)

run: main
	$(OUTPUT)

test-run:
	$(OUTPUT) $(OUTPUT_ARGS)

run-test:
	$(CC) $(TEST_FILE)  $(CFLAGS) -o $(BINARY_OUTPUT) -I $(INCLUDES)
	$(BINARY_OUTPUT)


clean:
	rm $(OUTPUT)

.PHONY: main run test-run run-test clean
