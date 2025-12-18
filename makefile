BIN_DIR = bin
SRC_DIR = src

build:
	gcc src/init.c -o bin/init

clean:
	rm -r ./bin/*
