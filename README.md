*This project has been created as part of the 42 curriculum by htutkoko.*

# cub3D

## Description
cub3D is a graphical project that explores the world of Raycasting. Inspired by the classic Wolfenstein 3D, this project implements a 3D first-person perspective in a maze using C and the MiniLibX library. The engine parses a scene description file (.cub) to render walls with textures, floor and ceiling colors, and handle player movement and rotation in real-time.

## Instructions

### Compilation
To compile the project, navigate to the `repo` directory and run:
```bash
make
```
This will generate the `cub3D` executable.

### Execution
Run the program with a valid map file as an argument:
```bash
./cub3D maps/subject.cub
```

### Controls
- **W, A, S, D**: Move the player.
- **Left/Right Arrows**: Rotate the view.
- **ESC**: Exit the program.

## Resources
- [Lode's Raycasting Tutorial](https://lodev.org/cgtutor/raycasting.html) - Fundamental resource for the DDA algorithm.
- [MiniLibX Documentation](https://harm-smits.github.io/42docs/libs/minilibx) - Guide for the MLX library.
- **AI Usage**: AI was used for architectural planning, implementing the DDA algorithm in C, and translating technical logic into Burmese documentation.
