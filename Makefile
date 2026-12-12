CC = gcc
CFLAGS = -Wall -Wextra -std=c11 -g

all: students

students: main.o student.o
	$(CC) $(CFLAGS) -o students main.o student.o

main.o: main.c student.h
	$(CC) $(CFLAGS) -c main.c

student.o: student.c student.h
	$(CC) $(CFLAGS) -c student.c

run: students
	./students

clean:
	rm -f *.o students

.PHONY: all run clean
