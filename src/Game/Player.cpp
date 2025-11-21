#include "../../include/Game/Player.hpp"
#include "../../include/Engine/Input.hpp"
#include "../../include/Utils/Math.hpp"
#include <iostream>

namespace Game {

Player::Player()
    : m_speed(300.0f)
    , m_wantsToShoot(false)
    , m_shootCooldown(0.2f)
    , m_shootTimer(0.0f) {
}

Player::~Player() {
}

bool Player::loadAssets(const std::string& texturePath) {
    if (!m_texture.loadFromFile(texturePath)) {
        std::cerr << "Error: Failed to load player texture: " << texturePath << std::endl;
        return false;
    }
    m_sprite.setTexture(m_texture);

    m_sprite.setScale(0.12f, 0.12f);

    sf::FloatRect bounds = m_sprite.getLocalBounds();
    m_sprite.setOrigin(bounds.width / 2.0f, bounds.height / 2.0f);

    return true;
}

void Player::update(float dt, sf::Vector2u winSize, const Engine::Input& input) {
    sf::Vector2f pos = m_sprite.getPosition();
    sf::FloatRect bounds = m_sprite.getLocalBounds();

    // Initialize position if at origin
    if (pos.x == 0.0f && pos.y == 0.0f) {
        pos.x = static_cast<float>(winSize.x) / 2.0f;
        pos.y = static_cast<float>(winSize.y) - bounds.height / 2.0f - 20.0f;
    }

    // Movement direction
    sf::Vector2f dir(0.0f, 0.0f);
    
    if (input.isKeyPressed(sf::Keyboard::W) || input.isKeyPressed(sf::Keyboard::Up)) {
        dir.y -= 1.0f;
    }
    if (input.isKeyPressed(sf::Keyboard::S) || input.isKeyPressed(sf::Keyboard::Down)) {
        dir.y += 1.0f;
    }
    if (input.isKeyPressed(sf::Keyboard::A) || input.isKeyPressed(sf::Keyboard::Left)) {
        dir.x -= 1.0f;
    }
    if (input.isKeyPressed(sf::Keyboard::D) || input.isKeyPressed(sf::Keyboard::Right)) {
        dir.x += 1.0f;
    }

    // Normalize diagonal movement
    if (Utils::Math::length(dir) > 0.0f) {
        dir = Utils::Math::normalize(dir);
    }
    
    pos += dir * m_speed * dt;

    // Clamp to window bounds
    float halfW = bounds.width / 2.0f;
    float halfH = bounds.height / 2.0f;
    
    pos.x = Utils::Math::clamp(pos.x, halfW, static_cast<float>(winSize.x) - halfW);
    pos.y = Utils::Math::clamp(pos.y, halfH, static_cast<float>(winSize.y) - halfH);

    m_sprite.setPosition(pos);

    // Shooting
    m_shootTimer -= dt;
    m_wantsToShoot = false;

    if (input.isKeyPressed(sf::Keyboard::Space) && m_shootTimer <= 0.0f) {
        m_wantsToShoot = true;
        m_shootTimer = m_shootCooldown;
    }
}

void Player::render(sf::RenderWindow& window) {
    window.draw(m_sprite);
}

sf::Vector2f Player::getPosition() const {
    return m_sprite.getPosition();
}

sf::FloatRect Player::getBounds() const {
    return m_sprite.getGlobalBounds();
}

bool Player::wantsToShoot() const {
    return m_wantsToShoot;
}

void Player::resetShoot() {
    m_wantsToShoot = false;
}

} // namespace Game