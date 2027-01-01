CFLAGS += -Wall -Wextra -ggdb

chip8: chip8.c
	gcc $(CFLAGS) -o chip8 chip8.c

run: chip8
	./chip8
