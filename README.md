# Descent

A small 2D runner game built with C++ and [raylib](https://www.raylib.com/).
The player runs to the right and must jump over incoming obstacles. The game
speeds up over time. Your best score is saved between runs.

## Controls

- `Space` / `Up` / `Enter` - jump
- `R` / `Space` / `Enter` - restart after game over
- `Esc` or close the window - quit

## Build

Requirements: a C++ compiler, raylib, and the X11/OpenGL development libraries.

```sh
g++ -o descent main.cpp player.cpp obstacle.cpp background.cpp \
    -lraylib -lGL -lm -lpthread -ldl -lX11 \
    -I/usr/local/include
```

Then run:

```sh
./descent
```

If raylib is installed in a custom prefix, add `-I<path>/include -L<path>/lib`.

## Project layout

- `main.cpp` - game loop, states, scoring, high score
- `player.cpp` / `player.hpp` - player movement and jump
- `obstacle.cpp` / `obstacle.hpp` - obstacle movement and respawn
- `background.cpp` / `background.hpp` - scrolling parallax background

## Assets

- `GDash.jpeg` - player sprite
- `enemy.png` - obstacle sprite
- `itachi.png` - background image

## Notes

The high score is stored in `highscore.txt` in the working directory.
