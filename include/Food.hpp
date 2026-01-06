#pragma once

#include <SFML/Graphics.hpp>
#include <random>
#include "Constants.hpp"

class Snake;

class Food {
public:
    Food();
    
    void spawn(const Snake& snake);
    void update(float deltaTime);
    void draw(sf::RenderWindow& window) const;
    
    sf::Vector2i getPosition() const { return m_position; }

private:
    sf::Vector2f gridToScreen(const sf::Vector2i& gridPos) const;
    
    sf::Vector2i m_position;
    float m_pulseTimer;
    float m_currentScale;
    
    std::mt19937 m_rng;
    std::uniform_int_distribution<int> m_distX;
    std::uniform_int_distribution<int> m_distY;
};
