CC=gcc
CFLAGS=-Wall -Wextra -std=c11

all: ordenacao

ordenacao: main.o ordenacao.o
	$(CC) $(CFLAGS) -o ordenacao main.o ordenacao.o

main.o: main.c ordenacao.h
	$(CC) $(CFLAGS) -c main.c

ordenacao.o: ordenacao.c ordenacao.h
	$(CC) $(CFLAGS) -c ordenacao.c

clean:
	rm -f *.o ordenacao
