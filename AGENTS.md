# Project Blueprint

## Goal

Build a small Doodle Jump style game in C++ for a test assignment.
The project should be beginner-friendly, easy to run in VS Code on Windows, and simple to explain during review.

## Working Style

- Explain important coding choices in plain language.
- Prefer small, safe steps over large rewrites.
- Keep architecture simple and practical.
- Before changing project structure, briefly say what will change.
- When a manual install or click is required, give exact step-by-step instructions.
- Add comments only where they help a beginner understand the code.

## Technical Direction

- Language: modern C++
- Build system: CMake
- Platform target: Windows PC
- Rendering/input/audio: prefer one lightweight 2D library
- Default library choice: `raylib`, unless the user asks for a different library
- Keep dependencies minimal and easy to build in VS Code

## Game Overview

This project is a 2D endless vertical platformer inspired by Doodle Jump.
The player controls a character that jumps upward automatically, lands on platforms, climbs as high as possible, collects bonuses, and loses when falling off the screen or hitting danger.

## Core Requirements

The game should include these minimum features:

- Endless vertical gameplay
- Automatic jumping after landing on a valid platform
- Left and right movement using keyboard input
- Upward-scrolling camera that follows player progress
- Endless procedural platform generation
- Score based on maximum height reached
- Game over when the player falls below the screen
- Restart after game over

## Controls

- `Left Arrow` or `A`: move left
- `Right Arrow` or `D`: move right
- Optional later: mouse movement as alternative control

## Gameplay Rules

- The player rises by jumping from platform to platform.
- The camera scrolls upward as the player climbs.
- The world continues endlessly.
- Score increases with height.
- If the player drops below the bottom boundary, the run ends.
- If enemies are enabled, collision with an enemy ends the run.

## Game Objects

### Player

- Has position, size, horizontal velocity, and vertical velocity
- Is affected by gravity
- Jumps automatically when landing on a platform from above
- Can move horizontally while airborne
- Triggers game over by falling below the visible world

### Platform Types

Required initial platform types:

- `Regular`: stable landing platform
- `Moving`: moves horizontally
- `Breakable`: breaks after being used once
- `Vanishing`: disappears after a short delay or after contact

### Power-ups

Planned power-ups:

- `Spring`: stronger jump than normal
- `Jetpack`: sustained upward boost for a short time
- `Trampoline`: super jump

Power-ups are optional until the basic game loop works.

### Obstacles

Planned obstacle type:

- `Monster`: touching it causes game over

Obstacles are optional until the basic platforming loop works.

## World Generation

- Platforms are generated procedurally above the current visible area.
- Old objects that are far below the camera should be removed.
- Difficulty should increase over time.

Difficulty scaling ideas:

- Increase moving platform frequency
- Decrease average safe platform density
- Add more fragile platforms
- Introduce enemies later in the run

## Scoring

- Primary score: maximum height reached
- Score should never decrease
- Show current score during gameplay
- Show final score on the game over screen

Optional later:

- Multipliers
- Combo bonuses
- Best score persistence

## Camera

- The camera follows the player upward
- The camera should not move downward with the player
- The player may fall within the visible screen, but once they fall below the bottom boundary, the game ends

## Physics And Collision

- Use simple arcade physics
- Apply constant gravity
- Only trigger a platform jump when the player is falling and collides from above
- Ignore bottom-side platform collisions
- Keep collision rules readable and predictable over physical realism

## Game States

The project should use simple top-level game states:

- `Menu` or direct start screen
- `Playing`
- `GameOver`

Optional later:

- `Paused`

## Project Architecture

Keep the architecture small and modular. Prefer a straightforward separation by responsibility.

Suggested folder structure:

```text
/
|-- CMakeLists.txt
|-- README.md
|-- assets/
|   |-- textures/
|   |-- sounds/
|   `-- fonts/
|-- src/
|   |-- main.cpp
|   |-- Game.h / Game.cpp
|   |-- Config.h
|   |-- math/
|   |-- core/
|   |-- entities/
|   |-- systems/
|   `-- ui/
`-- third_party/
```

Suggested code responsibilities:

- `main.cpp`: app entry point, window creation, main loop
- `Game`: owns high-level state, update loop, draw loop, restart flow
- `Config`: screen size, physics constants, spawn values, tuning parameters
- `entities/Player`: movement, gravity, jump behavior, player state
- `entities/Platform`: platform data and platform type
- `entities/PowerUp`: bonus behavior and type
- `entities/Monster`: obstacle behavior
- `systems/WorldGenerator`: spawn and recycle platforms, bonuses, and enemies
- `systems/CollisionSystem`: player interaction with platforms, power-ups, and enemies
- `systems/CameraController`: upward follow behavior
- `systems/ScoreSystem`: height-to-score tracking
- `ui/`: score text, start screen, game over screen

## Recommended Implementation Order

Build the game in small milestones:

1. Create window, main loop, and simple rectangle rendering
2. Add player movement, gravity, and jump physics
3. Add regular platforms and landing collision
4. Add upward camera follow and height-based scoring
5. Add endless procedural platform generation
6. Add game over and restart flow
7. Add moving and breakable platforms
8. Add vanishing platforms
9. Add power-ups
10. Add enemies
11. Add polish: sound, textures, menus, best score

## Scope Priorities

For the assignment, prioritize this order:

- First priority: a fully playable core loop
- Second priority: clean structure and readable code
- Third priority: a few varied platform types
- Fourth priority: polish and extra content

If time is limited, finish the core loop before adding monsters, jetpacks, sound, or visual polish.

## Code Quality Rules

- Prefer readable code over abstract patterns
- Keep classes small and focused
- Avoid deep inheritance hierarchies
- Favor simple structs and enums for game data where appropriate
- Use clear names for gameplay concepts
- Keep update logic deterministic and easy to debug

## Delivery Standard

- The project must build and run from VS Code with CMake
- The core game loop must work even if some optional features are missing
- The code should be organized so each gameplay system can be explained simply
- Add a short README once the project structure exists

## README Summary

Use this short description in the README when needed:

> This is a 2D endless platformer in which the player controls a character jumping upward across platforms. The goal is to reach the maximum height possible while avoiding falls and obstacles. Platforms and enemies are generated procedurally, and the difficulty increases over time.
