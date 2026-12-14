![screenshot](PROJET_SDL2/Images/Final.bmp)  
![screenshot](PROJET_SDL2/Images/ReadmePicture.bmp)  

# Garden Defense

A turn-based tower defense game inspired by *Plants vs. Zombies*, written in C. It comes in two versions: a graphical one using SDL2, and an ASCII art one for the terminal. It was developed as a university project (L3 Computer Science).

The project description is in `dev.pdf` (in french). It needs a C compiler (`gcc`) and `make`. SDL2 is only required for the graphical version.

## Running it

**Quick start:**

```
git clone https://github.com/theozvill/Projet-C.git
cd Projet-C
```

ASCII version (terminal, no dependency):

```
make ascii
cd PROJET_ASCII
./Jeu
```

SDL2 version (graphical interface, needs SDL2, see below):

```
make sdl
./PROJET_SDL2/Jeu
```

The SDL2 version finds its files wherever it is launched from. The ASCII version must be launched from inside `PROJET_ASCII`.

| Command | Effect |
| ------- | ------ |
| `make` | Builds the ASCII version (default) |
| `make ascii` / `make sdl` | Builds one version |
| `make all` | Builds both versions |
| `make valgrind` | Runs the ASCII version under Valgrind |
| `make clean` | Removes the object files and the executables |

**Installing SDL2** (graphical version only):

```
sudo apt install libsdl2-dev     # Debian / Ubuntu
brew install sdl2                # macOS
```

**Checking for memory leaks:** use the ASCII version, since SDL2 itself causes leaks that are outside our control.

```
make valgrind
```

Valgrind is not available on every system (it does not support recent macOS versions).

## Rules

- The game is played on a grid. Enemies come from one side and move towards your base on the other side.
- Each level is played in **turns**. On your turn, you:
  1. **may** place a turret on a free square, if you have enough resources;
  2. **must** then end your turn: your turrets attack, then the enemies move and attack according to their type.
- Each **turret type** has its own characteristics (cost, damage, range, health).
- Each **enemy type** has its own behaviour (speed, health, attack).
- **Winning:** survive all the waves of the level.
- **Losing:** an enemy reaches your base.
- **Infinite mode:** waves never stop and get harder. Your score is the number of waves survived.
- The **best scores** are saved, and a game in progress can be **saved** and loaded later.

## The two versions

| Version | Advantages |
| ------- | ---------- |
| **SDL2** | Graphical interface, turrets placed with the mouse |
| **ASCII** | Smoother, lighter on performance, can be checked with Valgrind |

## The game window

- **Main menu:** choose a level with the interactive menu, load a saved game, view the best scores, or start the infinite mode.
- **Your turn (SDL2):** click a turret in the shop, then click a free square of the grid to place it. Click the end-turn button to let the enemies play.
- **Your turn (ASCII):** type the turret and the square (see the on-screen instructions), then end your turn.
- At the end of a game, the score is compared with the saved best scores.

## Code layout

| Folder / file | Content |
| ------------- | ------- |
| `makefile` | Builds and runs both versions |
| `PROJET_SDL2/` | The graphical version (its own `makefile`) |
| `PROJET_ASCII/` | The terminal version (its own `makefile`) |
| `main.c` | Entry point of each version: menu and game loop |
| `src/` | The game logic (grid, turrets, enemies, turns, save and scores) and, in the SDL2 version, the display |
| `dev.pdf` | Project description and development report (in french)|

## Authors

Théo Zoghbi: [github.com/theozvill](https://github.com/theozvill)  
Iliam Souami: [github.com/Iliamsou](https://github.com/Iliamsou)
