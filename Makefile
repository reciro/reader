CC = gcc
CFLAGS = -g -Wall -Wextra
OUTPUT = binary/reader
OUTPUT_ARGS1 = src
OUTPUT_ARGS2 = doi
TEST_BINARY_OUTPUT_1 = binary/test_sha
TEST_BINARY_OUTPUT_2 = binary/test_watch
MAIN = src/main.c
FILE = src/hash.c src/watch.c
TEST_FILE_1 = tests/test_sha256.c $(FILE)
TEST_FILE_2 = tests/test_watch.c $(FILE)
INCLUDES = src

all: main

main: $(MAIN) $(FILE)
	$(CC) $(MAIN) $(FILE) $(CFLAGS) -o $(OUTPUT) -I $(INCLUDES)

run: main
	$(OUTPUT)

run-all-tests:
	#Test Case 1
	$(CC) $(TEST_FILE_1)  $(CFLAGS) -o $(TEST_BINARY_OUTPUT_1) -I $(INCLUDES)
	$(TEST_BINARY_OUTPUT_1)

	#---------------------------------------------------------------------------

	#Test Case 2
	$(CC) $(TEST_FILE_2)  $(CFLAGS) -o $(TEST_BINARY_OUTPUT_2) -I $(INCLUDES)
	$(TEST_BINARY_OUTPUT_2)

run-test-1:
	$(CC) $(TEST_FILE_1)  $(CFLAGS) -o $(TEST_BINARY_OUTPUT_1) -I $(INCLUDES)
	$(TEST_BINARY_OUTPUT_1)

run-test-2:
	$(CC) $(TEST_FILE_2)  $(CFLAGS) -o $(TEST_BINARY_OUTPUT_2) -I $(INCLUDES)
	$(TEST_BINARY_OUTPUT_2)

clean:
	rm $(OUTPUT)
	rm $(TEST_BINARY_OUTPUT_1)
	rm $(TEST_BINARY_OUTPUT_2)

.PHONY: main run clean run-all-tests run-test-1 run-test-2
