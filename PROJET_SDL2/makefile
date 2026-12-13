# Version graphique (SDL2). Necessite libsdl2-dev.

CC       = gcc
CFLAGS   = -Wall -Wextra -MMD -MP $(shell sdl2-config --cflags)
LDFLAGS  = $(shell sdl2-config --libs)

TARGET   = Jeu
SRC      = main.c $(wildcard src/*.c)
OBJ      = $(SRC:%.c=obj/%.o)

all: $(TARGET)

$(TARGET): $(OBJ)
	$(CC) $(OBJ) -o $@ $(LDFLAGS)

obj/%.o: %.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -rf obj $(TARGET)

# Dependances sur les .h generees par -MMD
-include $(OBJ:.o=.d)

.PHONY: all clean
