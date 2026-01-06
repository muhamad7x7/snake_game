#pragma once

enum class Direction {
    None,
    Up,
    Down,
    Left,
    Right
};

inline Direction getOpposite(Direction dir) {
    switch (dir) {
        case Direction::Up: return Direction::Down;
        case Direction::Down: return Direction::Up;
        case Direction::Left: return Direction::Right;
        case Direction::Right: return Direction::Left;
        default: return Direction::None;
    }
}
