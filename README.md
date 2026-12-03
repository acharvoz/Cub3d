# cub3D

A small raycasting engine written in C, in the spirit of Wolfenstein 3D, built as part of the 42 curriculum.

It reads a `.cub` scene file (wall textures, floor and ceiling colours, map), validates it, then renders a first-person 3D view in real time with textured walls and a minimap.

## Features

- `.cub` parser with full validation: textures, RGB colours, allowed characters, single player, map closed by walls
- DDA raycasting with textured walls (north / south / east / west)
- Minimap with the player's position and direction
- Smooth movement and rotation, clean exit on `Esc` or window close

## Build and run

Requirements: Linux, `cc`, X11 development libraries, the [MiniLibX](https://github.com/42Paris/minilibx-linux) in `./minilibx-linux` and the libft in `../libft`.

```sh
make
./cub3D map.cub
```

## Controls

| Key | Action |
|---|---|
| `W` `A` `S` `D` (or `Z` `Q` `S` `D` on AZERTY) | Move |
| `←` `→` | Rotate the camera |
| `Esc` | Quit |

## Scene file example

```
NO ./textures/north.xpm
SO ./textures/south.xpm
WE ./textures/west.xpm
EA ./textures/east.xpm

F 0,200,100
C 0,100,255

111111
100001
10N001
111111
```
