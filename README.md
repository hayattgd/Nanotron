# Nanotron

a DIY fantasy console where you can write your own things easily.

## Build

Required:
 - `git`
 - `cmake`
 - `make`
 - C/C++ Compiler

```sh
git clone https://github.com/hayattgd/Nanotron.git --recursive
cd Nanotron
mkdir build
cd build
cmake ..
cmake --build .
```

## Todo

- [x] Rendering
- [x] Filesystem (not tested yet)
- [ ] Lua scripting

## RAM map

```
0x0000 Framebuffer
0xE0FF Palette
0xE13F RESERVED
```

## Filesystem

Stores `/system` and `/home` in 2 separated `.bin` files.

```
first byte specifies version
and then Folder comes after version to define image folder

0x00 : Type

Types:
bit0 0:File / 1:Folder
bit1 Readonly

Folder:
0x01  : Child count
0x03  : Name length
0x05~ : Name
..Files/Folders..

File:
0x01  : File length
0x05  : Name length
0x06~ : Name
..File content..
```

