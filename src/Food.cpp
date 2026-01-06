#include "Food.hpp"
#include "Snake.hpp"
#include <cmath>

Food::Food() 
    : m_position(0, 0)
    , m_pulseTimer(0.0f)
    , m_currentScale(1.0f)
    , m_rng(std::random_device{}())
    , m_distX(0, Constants::GRID_WIDTH - 1)
    , m_distY(0, Constants::GRID_HEIGHT - 1)
{
}

void Food::spawn(const Snake& snake) {
    // Find a position not occupied by the snake
    do {
        m_position.x = m_distX(m_rng);
        m_position.y = m_distY(m_rng);
    } while (snake.isOnPosition(m_position));
    
    // Reset animation
    m_pulseTimer = 0.0f;
    m_currentScale = 0.1f; // Start small for spawn animation
}

void Food::update(float deltaTime) {
    m_pulseTimer += deltaTime;
    
    // Pulsing animation
    float pulse = std::sin(m_pulseTimer * 4.0f) * 0.1f + 0.9f;
    
    // Spawn animation (grow from small)
    if (m_currentScale < 1.0f) {
        m_currentScale += deltaTime * 5.0f;
        if (m_currentScale > 1.0f) m_currentScale = 1.0f;
    }
    
    m_currentScale = m_currentScale * pulse;
}

void Food::draw(sf::RenderWindow& window) const {
    float baseSize = Constants::CELL_SIZE * 0.7f;
    float size = baseSize * m_currentScale;
    
    // Main food circle
    sf::CircleShape food(size / 2.0f);
    food.setOrigin({size / 2.0f, size / 2.0f});
    food.setPosition(gridToScreen(m_position));
    food.setFillColor(sf::Color(
        Constants::Colors::FOOD_R,
        Constants::Colors::FOOD_G,
        Constants::Colors::FOOD_B
    ));
    
    // Glow effect (larger, semi-transparent circle behind)
    float glowSize = size * 1.4f;
    sf::CircleShape glow(glowSize / 2.0f);
    glow.setOrigin({glowSize / 2.0f, glowSize / 2.0f});
    glow.setPosition(gridToScreen(m_position));
    glow.setFillColor(sf::Color(
        Constants::Colors::FOOD_R,
        Constants::Colors::FOOD_G,
        Constants::Colors::FOOD_B,
        50  // Semi-transparent
    ));
    
    window.draw(glow);
    window.draw(food);
    
    // Highlight
    float highlightSize = size * 0.25f;
    sf::CircleShape highlight(highlightSize / 2.0f);
    highlight.setOrigin({highlightSize / 2.0f, highlightSize / 2.0f});
    sf::Vector2f highlightPos = gridToScreen(m_position);
    highlightPos.x -= size * 0.15f;
    highlightPos.y -= size * 0.15f;
    highlight.setPosition(highlightPos);
    highlight.setFillColor(sf::Color(255, 255, 255, 150));
    
    window.draw(highlight);
}

sf::Vector2f Food::gridToScreen(const sf::Vector2i& gridPos) const {
    return sf::Vector2f(
        Constants::GRID_OFFSET_X + gridPos.x * Constants::CELL_SIZE + Constants::CELL_SIZE / 2.0f,
        Constants::GRID_OFFSET_Y + gridPos.y * Constants::CELL_SIZE + Constants::CELL_SIZE / 2.0f
    );
}
