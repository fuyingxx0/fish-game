This is a C++ game built with SDL2 demonstrating object-oriented programming principles including inheritance, polymorphism, and encapsulation.

## Game Overview

This is a 2D game where you control a fish character. Your HP decreases over time, and you must avoid larger fish and jellyfish while eating smaller fish to recover health.

### Game Rules
- **HP Management**: Your HP decreases over time
- **Collision**: Bumping into larger fish or jellyfish will hurt you
- **Recovery**: Eat smaller fish to recover HP
- **Objective**: Survive as long as possible and achieve high scores

### Controls
- **W/S**: Move up and down
- **Spacebar**: Pause/Resume game
- **Any key** (except W/S): Return to start page after death

## Architecture

### Class Hierarchy
```
entity (Base Class)
├── player (Derived Class)
├── enemy (Derived Class) 
├── food (Derived Class)
└── obstacle (Derived Class)

box (Utility Class)
└── hitbox (Static Utility Class)

render (Graphics Management Class)
scene_info (Game State Management)
```

## Building the Project

### Prerequisites
- C++ compiler (GCC, Clang, or MSVC)
- SDL2 development libraries
- Make (for Unix/Linux) or compatible build system

### Dependencies
The project requires SDL2 and its extensions:
- SDL2 (core)
- SDL2_image (image loading)
- SDL2_mixer (audio)
- SDL2_ttf (font rendering)

### Build Instructions

#### Windows (with Dev-C++)
1. Open `SDL2_Devcpp.dev` in Dev-C++
2. Build the project (F11 or Build menu)

### Running the Game
After building, run the executable:
```bash
./SDL2_Devcpp.exe  # Windows

## Project Structure

```
├── main.cpp              # Main game loop and initialization
├── entity.hpp/cpp        # Base class for all game entities
├── player.hpp/cpp        # Player character implementation
├── enemy.hpp/cpp         # Enemy AI and behavior
├── food.hpp/cpp          # Food items and collection
├── obstacle.hpp/cpp      # Environmental obstacles
├── hitbox.hpp/cpp        # Collision detection system
├── box.hpp/cpp           # Bounding box utilities
├── render.hpp/cpp        # Graphics rendering and SDL2 management
├── scene_info.hpp/cpp    # Game scene management
├── map.cpp               # Level/map data
├── data/                 # Game data files
└── pic/                  # Image assets
```

## 🔧 Technical Details

- **Language**: C++11/14
- **Graphics**: SDL2 with hardware acceleration
- **Input**: SDL2 event handling
- **Collision**: Axis-aligned bounding box (AABB) system
- **Memory**: Manual memory management with RAII principles

## License & Usage Terms

### Code License
The **source code** in this project is available under the following terms:
- V **You CAN**: Use, modify, and distribute the code
- V **You MUST**: Include attribution to the original author
- V **You CAN**: Create derivative works and share them
- X **You CANNOT**: Claim the code as your own original work

**Attribution Requirement**: When using or sharing this code, you must include:
```
Based on code from: SYU FU YING - Fish Game
Original repository: https://github.com/fuyingxx0/fish-game
```

### Asset License
The **image assets, graphics, and artwork** in the `pic/` directory are:
- X **NOT** available for public use
- X **NOT** available for redistribution
- X **NOT** available for commercial purposes
- V **ONLY** for educational review of the code structure

These assets are the original creative work of the author and are protected by copyright.

### Example Attribution
If you create a project based on this code:
```cpp
/*
 * Game Engine based on:
 * Original Author: SYU FU YING
 * Project: Fish Game
 * Repository: https://github.com/fuyingxx0/fish-game
 * 
 * This code has been modified and extended for [Your Project Name]
 */
```

## Contributing

Contributions to the codebase are welcome! Please feel free to submit issues, feature requests, or pull requests. Remember to respect the attribution requirements above.
