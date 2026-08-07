CC=gcc
CFLAGS=-std=c11 -pedantic -D_XOPEN_SOURCE=700 -Wall -Werror 


dash: main.o cmd.o task_store.o task_cmd.o
	$(CC) -o $@ $^

main.o: main.c cmd.h
	$(CC) $(CFLAGS) -c main.c -o main.o

cmd.o: cmd.c cmd.h
	$(CC) $(CFLAGS) -c cmd.c -o cmd.o

task_cmd.o: task_cmd.c task_cmd.h
	$(CC) $(CFLAGS) -c task_cmd.c -o task_cmd.o

task_store.o: task_store.c task_store.h
	$(CC) $(CFLAGS) -c task_store.c -o task_store.o

clean:
	rm -f *.o dash vgcore*

.PHONY: clean all
