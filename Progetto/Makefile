CC=gcc
CFLAGS=-Wall -pthread
OBJS=server.c http.c utils.c
TARGET=server

all:
	$(CC) $(CFLAGS) $(OBJS) -o $(TARGET)

clean:
	rm -f $(TARGET)