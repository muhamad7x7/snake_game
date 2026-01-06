# Snake Game

A classic Snake game built with SFML featuring smooth animations and modern visuals.

## Features

- **Smooth Animations**: Interpolated movement with easing functions
- **Pulsing Food**: Animated food with glow effects
- **Score Tracking**: Current score and high score display
- **Pause/Resume**: Press P to pause the game
- **Progressive Difficulty**: Game speeds up as you score more points

## Controls

| Key | Action |
|-----|--------|
| W / ↑ | Move Up |
| S / ↓ | Move Down |
| A / ← | Move Left |
| D / → | Move Right |
| P | Pause/Resume |
| Space/Enter | Restart (after game over) |
| ESC | Quit |

## Prerequisites

- CMake 3.16 or higher
- SFML 2.5 or higher
- C++17 compatible compiler

## Installing SFML

### macOS (Homebrew)
```bash
brew install sfml
```

### Ubuntu/Debian
```bash
sudo apt-get install libsfml-dev
```

### Windows (vcpkg)
```bash
vcpkg install sfml
```

## Building

```bash
# Create build directory
mkdir build && cd build

# Configure
cmake ..

# Build
cmake --build .

# Run
./SnakeGame
```

## Project Structure

```
snake-game/
├── CMakeLists.txt
├── README.md
├── include/
│   ├── Constants.hpp    # Game configuration constants
│   ├── Direction.hpp    # Direction enum and utilities
│   ├── Game.hpp         # Main game class
│   ├── Snake.hpp        # Snake entity
│   ├── Food.hpp         # Food entity
│   └── Grid.hpp         # Grid rendering
└── src/
    ├── main.cpp         # Entry point
    ├── Game.cpp         # Game loop and logic
    ├── Snake.cpp        # Snake movement and rendering
    ├── Food.cpp         # Food spawning and animation
    └── Grid.cpp         # Grid background rendering
```

## Customization

Edit `include/Constants.hpp` to customize:
- Window size
- Grid dimensions
- Cell size
- Movement speed
- Colors

## License

MIT License
