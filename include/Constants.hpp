#pragma once

namespace Constants {
    // Window settings
    constexpr int WINDOW_WIDTH = 800;
    constexpr int WINDOW_HEIGHT = 600;
    constexpr int FRAME_RATE = 60;
        
    // Grid settings
    constexpr int CELL_SIZE = 25;
    constexpr int GRID_WIDTH = 28;
    constexpr int GRID_HEIGHT = 20;
    constexpr int GRID_OFFSET_X = (WINDOW_WIDTH - GRID_WIDTH * CELL_SIZE) / 2;
    constexpr int GRID_OFFSET_Y = (WINDOW_HEIGHT - GRID_HEIGHT * CELL_SIZE) / 2;
    
    // Game settings
    constexpr float BASE_MOVE_INTERVAL = 0.12f;  // Seconds between moves
    constexpr float ANIMATION_SPEED = 10.0f;     // Smooth movement interpolation
    
    // Colors (as RGB values)
    namespace Colors {
        constexpr int BG_R = 30, BG_G = 30, BG_B = 40;
        constexpr int GRID_R = 45, GRID_G = 45, GRID_B = 55;
        constexpr int SNAKE_HEAD_R = 100, SNAKE_HEAD_G = 200, SNAKE_HEAD_B = 100;
        constexpr int SNAKE_BODY_R = 80, SNAKE_BODY_G = 160, SNAKE_BODY_B = 80;
        constexpr int FOOD_R = 220, FOOD_G = 80, FOOD_B = 80;
    }
}
