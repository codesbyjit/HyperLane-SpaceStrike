#include "../../include/Game/GameWorld.hpp"
#include "../../include/Engine/Input.hpp"
#include "../../include/Utils/Random.hpp"
#include <iostream>

namespace Game {

GameWorld::GameWorld()
    : m_scrollSpeed(150.0f)
    , m_scrollOffset(0.0f)
    , m_scaledHeight(0.0f)
    , m_enemySpawnTimer(0.0f)
    , m_enemySpawnInterval(1.5f)
    , m_score(0) {
    Utils::Random::init();
}

GameWorld::~GameWorld() {
}

bool GameWorld::loadAssets(const std::string& backgroundPath, const std::string& playerPath,
                           const std::string& enemyPath, const std::string& bulletPath) {
    if (!m_backgroundTexture.loadFromFile(backgroundPath)) {
        std::cerr << "Error: Failed to load background texture: " << backgroundPath << std::endl;
        return false;
    }

    m_backgroundTexture.setRepeated(true);
    m_backgroundSprite1.setTexture(m_backgroundTexture);
    m_backgroundSprite2.setTexture(m_backgroundTexture);

    if (!m_player.loadAssets(playerPath)) {
        return false;
    }

    if (!m_enemyTexture.loadFromFile(enemyPath)) {
        std::cerr << "Error: Failed to load enemy texture: " << enemyPath << std::endl;
        return false;
    }

    if (!m_bulletTexture.loadFromFile(bulletPath)) {
        std::cerr << "Error: Failed to load bullet texture: " << bulletPath << std::endl;
        return false;
    }

    m_enemies.reserve(50);
    m_bullets.reserve(100);

    std::cout << "GameWorld assets loaded successfully" << std::endl;
    return true;
}

void GameWorld::setScrollSpeed(float speed) {
    m_scrollSpeed = speed;
}

int GameWorld::getScore() const {
    return m_score;
}

void GameWorld::scaleBackground(sf::Vector2u winSize) {
    sf::Vector2u texSize = m_backgroundTexture.getSize();

    float scaleX = static_cast<float>(winSize.x) / static_cast<float>(texSize.x);
    float scaleY = static_cast<float>(winSize.y) / static_cast<float>(texSize.y);

    m_backgroundSprite1.setScale(scaleX, scaleY);
    m_backgroundSprite2.setScale(scaleX, scaleY);

    m_scaledHeight = static_cast<float>(texSize.y) * scaleY;
}

void GameWorld::spawnEnemy(sf::Vector2u winSize) {
    float margin = 50.0f;
    float x = Utils::Random::floatRange(margin, static_cast<float>(winSize.x) - margin);
    float y = -50.0f;

    for (auto& enemy : m_enemies) {
        if (!enemy.isActive()) {
            enemy.init(m_enemyTexture, sf::Vector2f(x, y));
            return;
        }
    }

    Enemy newEnemy;
    newEnemy.init(m_enemyTexture, sf::Vector2f(x, y));
    m_enemies.push_back(newEnemy);
}

void GameWorld::spawnBullet(sf::Vector2f position) {
    sf::Vector2f velocity(0.0f, -500.0f);

    for (auto& bullet : m_bullets) {
        if (!bullet.isActive()) {
            bullet.init(m_bulletTexture, position, velocity);
            return;
        }
    }

    Bullet newBullet;
    newBullet.init(m_bulletTexture, position, velocity);
    m_bullets.push_back(newBullet);
}

void GameWorld::checkCollisions() {
    for (auto& bullet : m_bullets) {
        if (!bullet.isActive()) continue;

        for (auto& enemy : m_enemies) {
            if (!enemy.isActive()) continue;

            if (bullet.getBounds().intersects(enemy.getBounds())) {

                // disable both
                bullet.setActive(false);
                enemy.setActive(false);

                // score
                m_score += 10;

                // break to avoid double-collision
                break;
            }
        }
    }

    // Enemy hits player
    for (auto& enemy : m_enemies) {
        if (!enemy.isActive()) continue;

        if (enemy.getBounds().intersects(m_player.getBounds())) {
            // You can add health system later
            std::cout << "Player hit!" << std::endl;
            enemy.setActive(false);
        }
    }
}

void GameWorld::update(float dt, sf::Vector2u winSize, const Engine::Input& input) {
    scaleBackground(winSize);

    // Scroll downward
    m_scrollOffset += m_scrollSpeed * dt;

    if (m_scrollOffset >= m_scaledHeight)
        m_scrollOffset -= m_scaledHeight;

    m_backgroundSprite1.setPosition(0.0f, m_scrollOffset);
    m_backgroundSprite2.setPosition(0.0f, m_scrollOffset - m_scaledHeight);

    // Player
    m_player.update(dt, winSize, input);

    // Shooting
    if (m_player.wantsToShoot()) {
        spawnBullet(m_player.getPosition());
        m_player.resetShoot();
    }

    // Update bullets
    for (auto& bullet : m_bullets)
        bullet.update(dt);

    // Spawn enemies
    m_enemySpawnTimer += dt;
    if (m_enemySpawnTimer >= m_enemySpawnInterval) {
        spawnEnemy(winSize);
        m_enemySpawnTimer = 0.0f;
    }

    // Update enemies
    for (auto& enemy : m_enemies)
        enemy.update(dt, winSize);

    // Check collisions
    checkCollisions();
}

void GameWorld::render(sf::RenderWindow& window) {
    window.draw(m_backgroundSprite1);
    window.draw(m_backgroundSprite2);

    m_player.render(window);

    for (auto& bullet : m_bullets)
        bullet.render(window);

    for (auto& enemy : m_enemies)
        enemy.render(window);
}}