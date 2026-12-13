# Makefile racine : pilote les deux versions du jeu.
#   make          -> compile la version ASCII (aucune dependance)
#   make sdl      -> compile la version SDL2
#   make ascii    -> compile la version ASCII
#   make all      -> compile les deux versions
#   make valgrind -> lance la version ASCII sous Valgrind
#   make clean    -> supprime les fichiers generes

.DEFAULT_GOAL := ascii

all: ascii sdl

sdl:
	$(MAKE) -C PROJET_SDL2

ascii:
	$(MAKE) -C PROJET_ASCII

valgrind:
	$(MAKE) -C PROJET_ASCII valgrind

clean:
	$(MAKE) -C PROJET_SDL2 clean
	$(MAKE) -C PROJET_ASCII clean

.PHONY: all sdl ascii valgrind clean
