CC = cc
CPPFLAGS = -Isrc
CFLAGS = -std=c11 -Wall -Wextra -Wpedantic -Werror

.PHONY: all clean

all: agenda

agenda: src/main.c src/contato.c src/lista.c src/contato.h src/lista.h
	$(CC) $(CPPFLAGS) $(CFLAGS) src/main.c src/contato.c src/lista.c -o $@

clean:
	$(RM) agenda
