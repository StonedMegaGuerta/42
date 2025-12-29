CC = gcc

CFLAGS = -Wall -Wextra -Werror

hello : hello.o
	$(CC) $(CFLAGS) -o hello hello.o
%.o : %.c header.h
	$(CC) $(CFLAGS) -c hello.c



clean : 
	rm -f *.o hello