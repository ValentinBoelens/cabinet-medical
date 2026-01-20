CC = gcc
CFLAGS = -Wall -Wextra
EXEC = exe

all: $(EXEC)

$(EXEC): main.c fonction.c fonction.h
	$(CC) $(CFLAGS) -o $(EXEC) main.c fonction.c
clean: 
	rm -f $(EXEC)
