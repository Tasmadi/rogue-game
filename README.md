# Rogue (C)

A terminal-based, Rogue-inspired dungeon crawler developed in C for the Fundamentals of Programming course at Sharif University of Technology (2024–2025).

## Features

- Procedurally generated dungeon rooms, corridors, and multiple floors.
- Exploration with keyboard controls, hidden areas, and map/minimap views.
- Combat against different enemy types, with weapons and spells.
- Food, gold, health, hunger, inventory, and difficulty settings.
- Local player profiles, scoreboards, and saved-game/resume functionality.
- Terminal rendering using ncurses and optional audio playback using SDL2 and SDL2_mixer.

## Source

The game is implemented in a single C source file, `fop_project.c` (approximately 11,550 lines). This is an academic project, not a production-ready application.

## Dependencies and building

The source uses a C compiler, ncurses, SDL2, SDL2_mixer, and the standard math library. On a system with those development packages installed, an example build command is:

```sh
gcc fop_project.c -o rogue -lncursesw -lSDL2 -lSDL2_mixer -lm
./rogue
```

This command has not yet been verified in the current environment. Optional music tracks (`song1.mp3`, `song2.mp3`, and `song3.mp3`) are not included. Do not use real or reused passwords: the educational local account system stores user data in `userdata.dat` and is not designed for secure authentication.

## Course context

Created as an individual Fundamentals of Programming course project. The original course materials and preliminary repository are maintained separately.
