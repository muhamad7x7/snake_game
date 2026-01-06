#include "Grid.hpp"

Grid::Grid() {
    // Setup background
    m_background.setSize(sf::Vector2f(
        Constants::GRID_WIDTH * Constants::CELL_SIZE,
        Constants::GRID_HEIGHT * Constants::CELL_SIZE
    ));
    m_background.setPosition({static_cast<float>(Constants::GRID_OFFSET_X), static_cast<float>(Constants::GRID_OFFSET_Y)});
    m_background.setFillColor(sf::Color(
        Constants::Colors::BG_R,
        Constants::Colors::BG_G,
        Constants::Colors::BG_B
    ));
    m_background.setOutlineColor(sf::Color(
        Constants::Colors::GRID_R + 20,
        Constants::Colors::GRID_G + 20,
        Constants::Colors::GRID_B + 20
    ));
    m_background.setOutlineThickness(2.0f);
    
    // Setup grid lines
    int numVerticalLines = Constants::GRID_WIDTH + 1;
    int numHorizontalLines = Constants::GRID_HEIGHT + 1;
    int totalLines = numVerticalLines + numHorizontalLines;
    
    m_gridLines.setPrimitiveType(sf::PrimitiveType::Lines);
    m_gridLines.resize(totalLines * 2);
    
    sf::Color lineColor(
        Constants::Colors::GRID_R,
        Constants::Colors::GRID_G,
        Constants::Colors::GRID_B,
        100
    );
    
    int index = 0;
    
    // Vertical lines
    for (int x = 0; x <= Constants::GRID_WIDTH; ++x) {
        float xPos = Constants::GRID_OFFSET_X + x * Constants::CELL_SIZE;
        m_gridLines[index].position = sf::Vector2f(xPos, Constants::GRID_OFFSET_Y);
        m_gridLines[index].color = lineColor;
        m_gridLines[index + 1].position = sf::Vector2f(
            xPos, 
            Constants::GRID_OFFSET_Y + Constants::GRID_HEIGHT * Constants::CELL_SIZE
        );
        m_gridLines[index + 1].color = lineColor;
        index += 2;
    }
    
    // Horizontal lines
    for (int y = 0; y <= Constants::GRID_HEIGHT; ++y) {
        float yPos = Constants::GRID_OFFSET_Y + y * Constants::CELL_SIZE;
        m_gridLines[index].position = sf::Vector2f(Constants::GRID_OFFSET_X, yPos);
        m_gridLines[index].color = lineColor;
        m_gridLines[index + 1].position = sf::Vector2f(
            Constants::GRID_OFFSET_X + Constants::GRID_WIDTH * Constants::CELL_SIZE,
            yPos
        );
        m_gridLines[index + 1].color = lineColor;
        index += 2;
    }
}

void Grid::draw(sf::RenderWindow& window) const {
    window.draw(m_background);
    window.draw(m_gridLines);
}

bool Grid::isOutOfBounds(const sf::Vector2i& pos) {
    return pos.x < 0 || pos.x >= Constants::GRID_WIDTH ||
           pos.y < 0 || pos.y >= Constants::GRID_HEIGHT;
}

sf::Vector2f Grid::gridToScreen(const sf::Vector2i& gridPos) {
    return sf::Vector2f(
        Constants::GRID_OFFSET_X + gridPos.x * Constants::CELL_SIZE + Constants::CELL_SIZE / 2.0f,
        Constants::GRID_OFFSET_Y + gridPos.y * Constants::CELL_SIZE + Constants::CELL_SIZE / 2.0f
    );
}
