# verlet-points

Balls that fall and bounce off the walls, using Verlet integration, in C and SDL2.

**Created:** February 2026 or earlier  
**Last changed:** February 2026 or earlier

## About

Verlet integration doesn't store a velocity. It works it out from the difference between a ball's current and previous position, then adds the acceleration from the force on it. To bounce a ball, the program moves its previous position to the other side of it.

[verlet-sticks](https://github.com/sewmo/verlet-sticks) continues this by connecting the balls.

## Tools and libraries

- GCC
- [SDL2](https://www.libsdl.org)

## Building

```
gcc main.c -o main $(pkg-config --cflags --libs sdl2)
```

## Usage

```
$ ./main
```

Hold a mouse button to add balls. Press Q to quit.

## To do

- Collisions between balls. The function exists, but does nothing yet.

## Known bugs

- There is room for 100 balls and no limit, so holding the mouse button for about two seconds writes past the end of the arrays.
- Every ball is pushed to the left, because the random horizontal force is never positive.

## License

MIT, see [LICENSE](LICENSE).

Code by [sewmo](https://github.com/sewmo). Claude wrote this README and set up the repository.
