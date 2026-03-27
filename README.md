# Doodle Jump Clone

A small Doodle Jump style game written in C++ with `raylib` and built with CMake.

## Features

- Endless upward platforming
- Automatic jumping when landing on platforms
- Height-based score
- Procedural platform generation
- Multiple platform types:
  - regular
  - moving
  - breakable
  - vanishing
- Power-ups:
  - spring
  - trampoline
  - jetpack
- Monsters that end the run on contact
- Start screen and game over screen

## Controls

- `Left Arrow` or `A`: move left
- `Right Arrow` or `D`: move right
- `Enter` or `Space`: start or restart
- `Escape`: close the game window

## Build

`raylib` is downloaded automatically by CMake from the official `raylib 5.5` release archive.

```powershell
cmake -S . -B build -G "Visual Studio 18 2026" -A x64
cmake --build build --config Release
```

Run the game:

```powershell
.\build\Release\doodle_jump.exe
```

Optional hidden smoke test:

```powershell
.\build\Release\doodle_jump.exe --smoke-test
```
