CC = gcc
CFLAGS = -g -Wall -Wextra
OUTPUT = binary/reader
FILE = src/main.c src/hash.c
INCLUDES = src

all: main

main: $(FILE)
	$(CC) $(FILE) $(CFLAGS) -o $(OUTPUT) -I $(INCLUDES)

run: main
	./binary/reader

test:
	./binary/reader ./src/hash.c ./src/hash.h

clean:
	rm $(OUTPUT)

.PHONY: main run test clean
