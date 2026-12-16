# tinydash

tinydash is a tiny terminal-based game similar to "Geometry Dash".  It uses only standard POSIX libraries and can practically run on any system.

## Usage

Build it with make, then run ./main.  Jump over the enemies to increase your score.

If your character is at 1 row above the ground, you can press space again within the frame to double jump.
You can press space while jumping to instantly go down.

## Installing

Simply run make install.  You need to be root.

## Configuration

You can increase the number of enemies to make it harder for yourself by compiling like this:
```bash
# $X is what you want the number of enemies to be
make CFLAGS=-DNUM_ENM=$X
```
You can increase the number of stars by compiling like this:
```bash
make CFLAGS=-DNUM_STR=$X
```
You can change the frametime by compiling like this:
```bash
make CFLAGS=-DFRAMETIME=$X
```
You can customize the colors used by compiling with any of these macros defined as escape sequences:
- `GAM` game over text color
- `PLR` player color
- `ENM` enemy color
- `STR` star color
- `GRD` ground color
- `BCK` background color

## Creating custom renderers

Create a directory with a C file containing the functions `get_input`, `input_init`, `input_cleanup` and `map_render`. This file should compile to `librenderer.so`
Once you have that, compile tinydash like this:
```bash
make LIBDIR=/path/to/your/libdir
```
