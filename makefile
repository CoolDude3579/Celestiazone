CFLAGS = -std=c99 -Wall $(shell pkg-config --cflags raylib)
LIBS   = $(shell pkg-config --libs raylib)

game: main.c
	clang $(CFLAGS) main.c -o game $(LIBS)

run: game
	./game