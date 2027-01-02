#CFLAGS += -Wall -Wextra -ggdb
CFLAGS += -ggdb

LDLIBS += -lraylib

chip8: chip8.c
	gcc $(CFLAGS) -o chip8 chip8.c $(LDLIBS)

run: chip8
	./chip8
