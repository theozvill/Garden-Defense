all: sdl ascii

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