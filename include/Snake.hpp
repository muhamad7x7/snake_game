#pragma once

#include <SFML/Graphics.hpp>
#include <deque>
#include <vector>
#include "Direction.hpp"
#include "Constants.hpp"

struct SnakeSegment {
    sf::Vector2i gridPos;       // Current grid position
    sf::Vector2f visualPos;     // Interpolated visual position
    sf::Vector2f prevVisualPos; // Previous position for interpolation
};

class Snake {
public:
    Snake();
    
    void reset();
    void setDirection(Direction newDir);
    void update(float deltaTime);
    void move();
    void grow();
    
    bool checkSelfCollision() const;
    bool isOnPosition(const sf::Vector2i& pos) const;
    
    const std::deque<SnakeSegment>& getSegments() const { return m_segments; }
    sf::Vector2i getHeadPosition() const { return m_segments.front().gridPos; }
    Direction getDirection() const { return m_direction; }
    
    void draw(sf::RenderWindow& window) const;

private:
    sf::Vector2f gridToScreen(const sf::Vector2i& gridPos) const;
    void updateVisualPositions(float deltaTime);
    void drawSegment(sf::RenderWindow& window, const SnakeSegment& segment, 
                     bool isHead, float scale = 1.0f) const;
    
    std::deque<SnakeSegment> m_segments;
    Direction m_direction;
    Direction m_nextDirection;
    bool m_shouldGrow;
    float m_animationProgress;
};
