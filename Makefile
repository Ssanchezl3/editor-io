CC=gcc

CFLAGS=-Wall -Wextra -O2 -g

INCLUDES=-Iinclude

LDFLAGS=-lz -lcrypto

SRC=$(wildcard src/*.c)

OBJ=$(SRC:.c=.o)

TARGET=editor

all: $(TARGET)

$(TARGET): $(OBJ)
	$(CC) $(CFLAGS) $(OBJ) -o $(TARGET) $(LDFLAGS)

%.o: %.c
	$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@

clean:
	rm -f src/*.o $(TARGET)