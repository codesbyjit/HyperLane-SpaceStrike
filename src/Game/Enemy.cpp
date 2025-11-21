#include "../../include/Game/Enemy.hpp"
#include "../../include/Utils/Random.hpp"

namespace Game {

Enemy::Enemy()
    : m_speed(100.0f)
    , m_active(false) {
}

Enemy::~Enemy() {
}

void Enemy::init(const sf::Texture& texture, sf::Vector2f position) {
    m_sprite.setTexture(texture);
    
    sf::FloatRect bounds = m_sprite.getLocalBounds();
    m_sprite.setOrigin(bounds.width / 2.0f, bounds.height / 2.0f);
    m_sprite.setPosition(position);

    m_sprite.setScale(0.12f, 0.12f);
    
    // Rotate 180 degrees so enemy faces downward
    m_sprite.setRotation(180.0f);
    
    // Randomize speed a bit
    m_speed = Utils::Random::floatRange(80.0f, 150.0f);
    
    m_active = true;
}

void Enemy::update(float dt, sf::Vector2u winSize) {
    if (!m_active) return;

    sf::Vector2f pos = m_sprite.getPosition();
    pos.y += m_speed * dt;
    m_sprite.setPosition(pos);

    if (pos.y > static_cast<float>(winSize.y) + 100.0f) {
        m_active = false;
    }
}

void Enemy::render(sf::RenderWindow& window) {
    if (m_active) {
        window.draw(m_sprite);
    }
}

bool Enemy::isActive() const {
    return m_active;
}

void Enemy::setActive(bool active) {
    m_active = active;
}

sf::FloatRect Enemy::getBounds() const {
    return m_sprite.getGlobalBounds();
}

sf::Vector2f Enemy::getPosition() const {
    return m_sprite.getPosition();
}

void Enemy::setPosition(sf::Vector2f position) {
    m_sprite.setPosition(position);
}

} // namespace Game