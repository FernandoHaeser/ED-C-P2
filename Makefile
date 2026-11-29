CC = cc
CPPFLAGS = -Isrc
CFLAGS = -std=c11 -Wall -Wextra -Wpedantic -Werror

.PHONY: all clean

all: agenda

agenda: src/main.c src/contato.c src/lista.c src/menu.c src/validacoes.c src/contato.h src/lista.h src/menu.h src/validacoes.h
	$(CC) $(CPPFLAGS) $(CFLAGS) src/main.c src/contato.c src/lista.c src/menu.c src/validacoes.c -o $@

clean:
	$(RM) agenda
