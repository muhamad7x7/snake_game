#include "Game.hpp"
#include <sstream>
#include <iomanip>
#include <iostream>

Game::Game()
    : m_window(sf::VideoMode({Constants::WINDOW_WIDTH, Constants::WINDOW_HEIGHT}), 
               "Snake Game", sf::Style::Close)
    , m_fontLoaded(false)
    , m_state(GameState::Playing)
    , m_score(0)
    , m_highScore(0)
    , m_moveTimer(0.0f)
    , m_moveInterval(Constants::BASE_MOVE_INTERVAL)
{
    m_window.setFramerateLimit(Constants::FRAME_RATE);
    
    // Try to load system font
    // On macOS, try common system fonts
    const std::vector<std::string> fontPaths = {
        "/System/Library/Fonts/Helvetica.ttc",
        "/System/Library/Fonts/SFNSMono.ttf",
        "/Library/Fonts/Arial.ttf",
        "/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf",  // Linux
        "C:\\Windows\\Fonts\\arial.ttf"  // Windows
    };
    
    for (const auto& path : fontPaths) {
        if (m_font.openFromFile(path)) {
            m_fontLoaded = true;
            break;
        }
    }
    
    m_food.spawn(m_snake);
}

void Game::run() {
    sf::Clock clock;
    
    while (m_window.isOpen()) {
        float deltaTime = clock.restart().asSeconds();
        
        processEvents();
        update(deltaTime);
        render();
    }
}

void Game::processEvents() {
    while (const std::optional event = m_window.pollEvent()) {
        if (event->is<sf::Event::Closed>()) {
            m_window.close();
        } else if (const auto* keyPressed = event->getIf<sf::Event::KeyPressed>()) {
            handleKeyPress(keyPressed->scancode);
        }
    }
}

void Game::handleKeyPress(sf::Keyboard::Scancode scancode) {
    std::cout << "Key pressed: " << static_cast<int>(scancode) << std::endl;
    if (m_state == GameState::Playing) {
        if (scancode == sf::Keyboard::Scancode::W || scancode == sf::Keyboard::Scancode::Up) {
            std::cout << "Setting direction UP" << std::endl;
            m_snake.setDirection(Direction::Up);
        } else if (scancode == sf::Keyboard::Scancode::S || scancode == sf::Keyboard::Scancode::Down) {
            m_snake.setDirection(Direction::Down);
        } else if (scancode == sf::Keyboard::Scancode::A || scancode == sf::Keyboard::Scancode::Left) {
            m_snake.setDirection(Direction::Left);
        } else if (scancode == sf::Keyboard::Scancode::D || scancode == sf::Keyboard::Scancode::Right) {
            m_snake.setDirection(Direction::Right);
        } else if (scancode == sf::Keyboard::Scancode::P) {
            m_state = GameState::Paused;
        }
    } else if (m_state == GameState::Paused) {
        if (scancode == sf::Keyboard::Scancode::P) {
            m_state = GameState::Playing;
        }
    } else if (m_state == GameState::GameOver) {
        if (scancode == sf::Keyboard::Scancode::Space || scancode == sf::Keyboard::Scancode::Enter) {
            resetGame();
        }
    }
    
    if (scancode == sf::Keyboard::Scancode::Escape) {
        m_window.close();
    }
}

void Game::update(float deltaTime) {
    if (m_state != GameState::Playing) {
        return;
    }
    
    // Update animations
    m_snake.update(deltaTime);
    m_food.update(deltaTime);
    
    // Movement timer
    m_moveTimer += deltaTime;
    if (m_moveTimer >= m_moveInterval) {
        m_moveTimer = 0.0f;
        
        // Move the snake (it will check internally if it has a direction)
        m_snake.move();
        if (m_snake.getDirection() != Direction::None) {
            checkCollisions();
        }
    }
}

void Game::checkCollisions() {
    sf::Vector2i headPos = m_snake.getHeadPosition();
    
    // Wall collision
    if (Grid::isOutOfBounds(headPos)) {
        m_state = GameState::GameOver;
        return;
    }
    
    // Self collision
    if (m_snake.checkSelfCollision()) {
        m_state = GameState::GameOver;
        return;
    }
    
    // Food collision
    if (headPos == m_food.getPosition()) {
        m_snake.grow();
        m_score += 10;
        
        if (m_score > m_highScore) {
            m_highScore = m_score;
        }
        
        // Speed up slightly
        m_moveInterval = Constants::BASE_MOVE_INTERVAL * (1.0f - m_score * 0.001f);
        if (m_moveInterval < 0.05f) {
            m_moveInterval = 0.05f;
        }
        
        m_food.spawn(m_snake);
    }
}

void Game::resetGame() {
    m_snake.reset();
    m_food.spawn(m_snake);
    m_score = 0;
    m_moveTimer = 0.0f;
    m_moveInterval = Constants::BASE_MOVE_INTERVAL;
    m_state = GameState::Playing;
}

void Game::render() {
    m_window.clear(sf::Color(20, 20, 30));
    
    m_grid.draw(m_window);
    m_food.draw(m_window);
    m_snake.draw(m_window);
    
    drawUI();
    
    if (m_state == GameState::GameOver) {
        drawGameOver();
    } else if (m_state == GameState::Paused) {
        drawPaused();
    }
    
    m_window.display();
}

void Game::drawUI() {
    if (!m_fontLoaded) return;
    
    // Score
    std::stringstream ss;
    ss << "Score: " << m_score;
    sf::Text scoreText(m_font, ss.str(), 20);
    scoreText.setFillColor(sf::Color::White);
    scoreText.setPosition({10.f, 5.f});
    m_window.draw(scoreText);
    
    // High Score
    ss.str("");
    ss << "High Score: " << m_highScore;
    sf::Text highScoreText(m_font, ss.str(), 20);
    highScoreText.setFillColor(sf::Color(200, 200, 200));
    highScoreText.setPosition({static_cast<float>(Constants::WINDOW_WIDTH - 150), 5.f});
    m_window.draw(highScoreText);
    
    // Controls hint
    sf::Text controlsText(m_font, "WASD/Arrows: Move | P: Pause | ESC: Quit", 14);
    controlsText.setFillColor(sf::Color(150, 150, 150));
    controlsText.setPosition({10.f, static_cast<float>(Constants::WINDOW_HEIGHT - 25)});
    m_window.draw(controlsText);
}

void Game::drawGameOver() {
    // Semi-transparent overlay
    sf::RectangleShape overlay(sf::Vector2f(Constants::WINDOW_WIDTH, Constants::WINDOW_HEIGHT));
    overlay.setFillColor(sf::Color(0, 0, 0, 150));
    m_window.draw(overlay);
    
    if (!m_fontLoaded) return;
    
    // Game Over text
    sf::Text gameOverText(m_font, "GAME OVER", 48);
    gameOverText.setFillColor(sf::Color(220, 80, 80));
    gameOverText.setStyle(sf::Text::Bold);
    
    sf::FloatRect bounds = gameOverText.getLocalBounds();
    gameOverText.setOrigin({bounds.size.x / 2, bounds.size.y / 2});
    gameOverText.setPosition({Constants::WINDOW_WIDTH / 2.f, Constants::WINDOW_HEIGHT / 2.f - 40});
    m_window.draw(gameOverText);
    
    // Final score
    std::stringstream ss;
    ss << "Final Score: " << m_score;
    sf::Text finalScoreText(m_font, ss.str(), 24);
    finalScoreText.setFillColor(sf::Color::White);
    
    bounds = finalScoreText.getLocalBounds();
    finalScoreText.setOrigin({bounds.size.x / 2, bounds.size.y / 2});
    finalScoreText.setPosition({Constants::WINDOW_WIDTH / 2.f, Constants::WINDOW_HEIGHT / 2.f + 20});
    m_window.draw(finalScoreText);
    
    // Restart hint
    sf::Text restartText(m_font, "Press SPACE or ENTER to restart", 18);
    restartText.setFillColor(sf::Color(180, 180, 180));
    
    bounds = restartText.getLocalBounds();
    restartText.setOrigin({bounds.size.x / 2, bounds.size.y / 2});
    restartText.setPosition({Constants::WINDOW_WIDTH / 2.f, Constants::WINDOW_HEIGHT / 2.f + 60});
    m_window.draw(restartText);
}

void Game::drawPaused() {
    // Semi-transparent overlay
    sf::RectangleShape overlay(sf::Vector2f(Constants::WINDOW_WIDTH, Constants::WINDOW_HEIGHT));
    overlay.setFillColor(sf::Color(0, 0, 0, 100));
    m_window.draw(overlay);
    
    if (!m_fontLoaded) return;
    
    sf::Text pausedText(m_font, "PAUSED", 48);
    pausedText.setFillColor(sf::Color::White);
    pausedText.setStyle(sf::Text::Bold);
    
    sf::FloatRect bounds = pausedText.getLocalBounds();
    pausedText.setOrigin({bounds.size.x / 2, bounds.size.y / 2});
    pausedText.setPosition({Constants::WINDOW_WIDTH / 2.f, Constants::WINDOW_HEIGHT / 2.f - 20});
    m_window.draw(pausedText);
    
    sf::Text resumeText(m_font, "Press P to resume", 20);
    resumeText.setFillColor(sf::Color(180, 180, 180));
    
    bounds = resumeText.getLocalBounds();
    resumeText.setOrigin({bounds.size.x / 2, bounds.size.y / 2});
    resumeText.setPosition({Constants::WINDOW_WIDTH / 2.f, Constants::WINDOW_HEIGHT / 2.f + 30});
    m_window.draw(resumeText);
}
