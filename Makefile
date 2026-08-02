CC=gcc
CFLAGS = -Wall -Wextra

FILES = src/main.c src/game.c

all: $(FILES)
	mkdir -p build
	$(CC) $(CFLAGS) $^ -o build/run

test: $(FILES) tests/test.c
	mkdir -p build
	$(CC) $(CFLAGS) $^ -o build/test_game

run:
	./build/run

run_test:
	./build/test_game

clean:
	rm -rf build