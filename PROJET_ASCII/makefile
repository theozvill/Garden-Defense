# Version terminal (ASCII). Aucune bibliotheque externe.

CC       = gcc
CFLAGS   = -Wall -Wextra -g -MMD -MP

TARGET   = Jeu
SRC      = main.c $(wildcard src/*.c)
OBJ      = $(SRC:%.c=obj/%.o)

all: $(TARGET)

$(TARGET): $(OBJ)
	$(CC) $(OBJ) -o $@

obj/%.o: %.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

valgrind: $(TARGET)
	valgrind --leak-check=full --show-leak-kinds=all ./$(TARGET)

clean:
	rm -rf obj $(TARGET)

# Dependances sur les .h generees par -MMD
-include $(OBJ:.o=.d)

.PHONY: all valgrind clean
