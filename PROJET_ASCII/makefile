CC     = gcc
CFLAGS = -Wall -Wextra -g
SRC    = main.c $(wildcard src/*.c)
OBJ    = $(SRC:.c=.o)
TARGET = Jeu

all: $(TARGET)

$(TARGET): $(OBJ)
	$(CC) $(OBJ) -o $@

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

valgrind: $(TARGET)
	valgrind --leak-check=full ./$(TARGET)

clean:
	rm -f $(OBJ) $(TARGET)

.PHONY: all clean valgrind