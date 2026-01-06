#include "Snake.hpp"
#include <cmath>

Snake::Snake() {
    reset();
}

void Snake::reset() {
    m_segments.clear();
    m_direction = Direction::None;
    m_nextDirection = Direction::None;
    m_shouldGrow = false;
    m_animationProgress = 1.0f;
    
    // Start in the middle of the grid with 3 segments
    int startX = Constants::GRID_WIDTH / 2;
    int startY = Constants::GRID_HEIGHT / 2;
    
    for (int i = 0; i < 3; ++i) {
        SnakeSegment segment;
        segment.gridPos = {startX + i, startY};
        segment.visualPos = gridToScreen(segment.gridPos);
        segment.prevVisualPos = segment.visualPos;
        m_segments.push_back(segment);
    }
}

void Snake::setDirection(Direction newDir) {
    if (newDir == Direction::None) return;
    
    // Prevent reversing direction
    if (m_direction != Direction::None && newDir == getOpposite(m_direction)) {
        return;
    }
    
    m_nextDirection = newDir;
}

void Snake::update(float deltaTime) {
    updateVisualPositions(deltaTime);
}

void Snake::move() {
    if (m_nextDirection != Direction::None) {
        m_direction = m_nextDirection;
    }
    
    if (m_direction == Direction::None) return;
    
    // Calculate new head position
    sf::Vector2i newHeadPos = m_segments.front().gridPos;
    switch (m_direction) {
        case Direction::Up:    newHeadPos.y -= 1; break;
        case Direction::Down:  newHeadPos.y += 1; break;
        case Direction::Left:  newHeadPos.x -= 1; break;
        case Direction::Right: newHeadPos.x += 1; break;
        default: break;
    }
    
    // Store previous positions for smooth animation
    for (auto& segment : m_segments) {
        segment.prevVisualPos = segment.visualPos;
    }
    
    // Create new head
    SnakeSegment newHead;
    newHead.gridPos = newHeadPos;
    newHead.visualPos = m_segments.front().visualPos; // Start from old head position
    newHead.prevVisualPos = newHead.visualPos;
    
    m_segments.push_front(newHead);
    
    // Remove tail unless growing
    if (!m_shouldGrow) {
        m_segments.pop_back();
    }
    m_shouldGrow = false;
    
    // Reset animation
    m_animationProgress = 0.0f;
}

void Snake::grow() {
    m_shouldGrow = true;
}

bool Snake::checkSelfCollision() const {
    if (m_segments.size() < 2) return false;
    
    const sf::Vector2i& headPos = m_segments.front().gridPos;
    for (size_t i = 1; i < m_segments.size(); ++i) {
        if (m_segments[i].gridPos == headPos) {
            return true;
        }
    }
    return false;
}

bool Snake::isOnPosition(const sf::Vector2i& pos) const {
    for (const auto& segment : m_segments) {
        if (segment.gridPos == pos) {
            return true;
        }
    }
    return false;
}

sf::Vector2f Snake::gridToScreen(const sf::Vector2i& gridPos) const {
    return sf::Vector2f(
        Constants::GRID_OFFSET_X + gridPos.x * Constants::CELL_SIZE + Constants::CELL_SIZE / 2.0f,
        Constants::GRID_OFFSET_Y + gridPos.y * Constants::CELL_SIZE + Constants::CELL_SIZE / 2.0f
    );
}

void Snake::updateVisualPositions(float deltaTime) {
    m_animationProgress += deltaTime * Constants::ANIMATION_SPEED;
    if (m_animationProgress > 1.0f) {
        m_animationProgress = 1.0f;
    }
    
    // Smooth easing function (ease-out cubic)
    float t = m_animationProgress;
    float easedT = 1.0f - (1.0f - t) * (1.0f - t) * (1.0f - t);
    
    for (auto& segment : m_segments) {
        sf::Vector2f targetPos = gridToScreen(segment.gridPos);
        segment.visualPos = segment.prevVisualPos + (targetPos - segment.prevVisualPos) * easedT;
    }
}

void Snake::draw(sf::RenderWindow& window) const {
    // Draw body segments (back to front for proper layering)
    for (size_t i = m_segments.size() - 1; i > 0; --i) {
        float bodyScale = 0.85f - (static_cast<float>(i) / m_segments.size()) * 0.15f;
        drawSegment(window, m_segments[i], false, bodyScale);
    }
    
    // Draw head last (on top)
    if (!m_segments.empty()) {
        drawSegment(window, m_segments.front(), true, 0.9f);
    }
}

void Snake::drawSegment(sf::RenderWindow& window, const SnakeSegment& segment, 
                        bool isHead, float scale) const {
    float size = Constants::CELL_SIZE * scale;
    
    sf::RectangleShape rect(sf::Vector2f(size, size));
    rect.setOrigin({size / 2.0f, size / 2.0f});
    rect.setPosition(segment.visualPos);
    
    // Rounded corners effect using rotation
    rect.setRotation(sf::degrees(0));
    
    if (isHead) {
        rect.setFillColor(sf::Color(
            Constants::Colors::SNAKE_HEAD_R,
            Constants::Colors::SNAKE_HEAD_G,
            Constants::Colors::SNAKE_HEAD_B
        ));
        
        // Draw eyes
        float eyeSize = size * 0.15f;
        float eyeOffset = size * 0.2f;
        sf::CircleShape eye(eyeSize);
        eye.setOrigin({eyeSize, eyeSize});
        eye.setFillColor(sf::Color::White);
        
        sf::Vector2f eyePos1 = segment.visualPos;
        sf::Vector2f eyePos2 = segment.visualPos;
        
        switch (m_direction) {
            case Direction::Up:
                eyePos1 += sf::Vector2f(-eyeOffset, -eyeOffset);
                eyePos2 += sf::Vector2f(eyeOffset, -eyeOffset);
                break;
            case Direction::Down:
                eyePos1 += sf::Vector2f(-eyeOffset, eyeOffset);
                eyePos2 += sf::Vector2f(eyeOffset, eyeOffset);
                break;
            case Direction::Left:
                eyePos1 += sf::Vector2f(-eyeOffset, -eyeOffset);
                eyePos2 += sf::Vector2f(-eyeOffset, eyeOffset);
                break;
            case Direction::Right:
            default:
                eyePos1 += sf::Vector2f(eyeOffset, -eyeOffset);
                eyePos2 += sf::Vector2f(eyeOffset, eyeOffset);
                break;
        }
        
        window.draw(rect);
        eye.setPosition(eyePos1);
        window.draw(eye);
        eye.setPosition(eyePos2);
        window.draw(eye);
    } else {
        // Gradient effect for body - darker towards tail
        rect.setFillColor(sf::Color(
            Constants::Colors::SNAKE_BODY_R,
            Constants::Colors::SNAKE_BODY_G,
            Constants::Colors::SNAKE_BODY_B
        ));
        window.draw(rect);
    }
}
