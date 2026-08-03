CC=gcc
CFLAGS=-std=c11 -pedantic -D_XOPEN_SOURCE=700 -Wall -Werror 

dash: main.o cmd.o
	$(CC) -o $@ $^

main.o: main.c cmd.h
	$(CC) $(CFLAGS) -c main.c -o main.o

cmd.o: cmd.c cmd.h
	$(CC) $(CFLAGS) -c cmd.c -o cmd.o

