# Makefile du TP 1 : la bibliotheque mini_lib et ses tests.
# sbrk() n'est plus dans POSIX.1-2008 : _DEFAULT_SOURCE est necessaire pour que la glibc le declare.
CC      = gcc
CFLAGS  = -std=c11 -D_DEFAULT_SOURCE -Wall -Wextra -Werror -pedantic -g -I src/mini_lib
LIB     = src/mini_lib/mini_io.c src/mini_lib/mini_memory.c src/mini_lib/mini_string.c

# exemples et petits programmes de test : « make exemple_sbrk », « make exemple_printf »
exemple_sbrk: exemples/exemple_sbrk.c
	$(CC) $(CFLAGS) $< -o $@

exemple_printf: tests/exemple_printf.c $(LIB) src/mini_lib/mini_lib.h
	$(CC) $(CFLAGS) $< $(LIB) -o $@

# VOTRE programme d'essai (tests/main.c) : « make essai » le compile avec votre bibliotheque puis le lance
essai: tests/main.c $(LIB) src/mini_lib/mini_lib.h
	$(CC) $(CFLAGS) tests/main.c $(LIB) -o essai && { ./essai; true; }

# tests fournis de toute la bibliotheque : « make test-lib »
test-lib: tests/test_mini_lib.c $(LIB)
	$(CC) $(CFLAGS) tests/test_mini_lib.c $(LIB) -o test_mini_lib && { ./test_mini_lib; true; }

test: test-lib

clean:
	rm -f test_mini_lib test_asan essai exemple_sbrk exemple_printf mini_t.tmp essai.txt
