#pragma once

#include <SFML/Graphics.hpp>
#include <memory>
#include "Snake.hpp"
#include "Food.hpp"
#include "Grid.hpp"
#include "Constants.hpp"

enum class GameState {
    Playing,
    Paused,
    GameOver
};

class Game {
public:
    Game();
    
    void run();

private:
    void processEvents();
    void update(float deltaTime);
    void render();
    
    void handleKeyPress(sf::Keyboard::Scancode scancode);
    void resetGame();
    void checkCollisions();
    
    void drawUI();
    void drawGameOver();
    void drawPaused();
    
    sf::RenderWindow m_window;
    sf::Font m_font;
    bool m_fontLoaded;
    
    Grid m_grid;
    Snake m_snake;
    Food m_food;
    
    GameState m_state;
    int m_score;
    int m_highScore;
    
    float m_moveTimer;
    float m_moveInterval;
};
