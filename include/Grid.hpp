#pragma once

#include <SFML/Graphics.hpp>
#include "Constants.hpp"

class Grid {
public:
    Grid();
    
    void draw(sf::RenderWindow& window) const;
    
    static bool isOutOfBounds(const sf::Vector2i& pos);
    static sf::Vector2f gridToScreen(const sf::Vector2i& gridPos);

private:
    sf::RectangleShape m_background;
    sf::VertexArray m_gridLines;
};
