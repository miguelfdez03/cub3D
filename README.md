*This project has been created as part of the 42 curriculum by miguel-f, jose-daf.*

# cub3D

## Description

`cub3D` is a 42 graphics project inspired by early FPS games such as Wolfenstein 3D.
Its goal is to render a pseudo-3D world from a 2D map using raycasting.

This repository implements:

- DDA raycasting for wall projection
- Real-time movement and camera rotation
- Texture mapping for `NO`, `SO`, `WE`, `EA` wall faces
- Floor and ceiling color parsing (`F`, `C`)
- Strict `.cub` parser and map validation

Main learning topics:

- Low-level rendering loop design
- Coordinate math and camera planes
- Input handling and collision checks
- Robust parsing and error handling in C

## Instructions

### Requirements

- `cc` (with support for `-Wall -Wextra -Werror`)
- `make`
- `cmake` (used to build `MLX42`)
- Linux runtime libraries required by this project link step:
   `glfw`, `m`, `dl`, `pthread`

### Compilation

From repository root:

```bash
make
```

Useful targets:

- `make`
- `make clean`
- `make fclean`
- `make re`

### Execution

```bash
./cub3D <map.cub>
```

Example:

```bash
./cub3D maps/a.cub
```

If called with wrong arguments:

```text
Error
Usage: ./cub3D <map.cub>
```

### Controls

- `W`: move forward
- `S`: move backward
- `A`: strafe left
- `D`: strafe right
- `Left Arrow`: rotate left
- `Right Arrow`: rotate right
- `ESC`: exit

### `.cub` File Rules

The map file must provide:

1. Texture lines: `NO`, `SO`, `WE`, `EA`
2. Color lines: `F r,g,b`, `C r,g,b`
3. A map grid using only: `0`, `1`, `N`, `S`, `E`, `W`, and spaces

Current parser behavior in this codebase:

- File name must be a non-hidden `*.cub`
- Texture paths must be present and unique
- RGB values must be in the `0..255` range
- Exactly one player spawn is required
- Map must be closed (border + flood-fill validation)

### Test Helpers

- `try.sh`: runs many bundled test maps
- `valgrind_maps.sh`: runs leak checks on selected maps

Examples:

```bash
bash try.sh
bash valgrind_maps.sh
```

## Resources

### Subject and Project Material

- `en.subject.cub3d.pdf` (project requirements)
- `MLX42/README.md` (library build/link documentation)

### Classic References

- Lode Vandevenne, Raycasting tutorial:
   https://lodev.org/cgtutor/raycasting.html
- Permadi, Raycasting tutorial series:
   https://permadi.com/1996/05/ray-casting-tutorial-table-of-contents/
- DDA line algorithm (background):
   https://en.wikipedia.org/wiki/Digital_differential_analyzer_(graphics_algorithm)

### AI Usage Disclosure

AI assistance was used in this repository for support tasks, mainly:

- Drafting and refining project documentation (`README.md`)
- Translating and polishing code comments to English
- Reviewing wording and clarity of developer-facing text

Core implementation decisions and coding for parser/raycasting/game logic were
developed and integrated by the project authors.

## Project Structure

- `src/executor/`: rendering, raycasting, input, movement
- `src/parser/`: `.cub` parsing and validations
- `include/`: shared headers
- `libft/`: custom utility library
- `MLX42/`: graphics dependency
- `maps/`: valid and invalid map fixtures
- `image/`: texture assets
