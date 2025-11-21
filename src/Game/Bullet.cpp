#include "../../include/Game/Bullet.hpp"

namespace Game {

Bullet::Bullet()
    : m_velocity(0.0f, 0.0f)
    , m_active(false) {
}

Bullet::~Bullet() {
}

void Bullet::init(const sf::Texture& texture, sf::Vector2f position, sf::Vector2f velocity) {
    m_sprite.setTexture(texture);
    
    sf::FloatRect bounds = m_sprite.getLocalBounds();
    m_sprite.setOrigin(bounds.width / 2.0f, bounds.height / 2.0f);
    m_sprite.setPosition(position);

    m_sprite.setScale(0.06f, 0.06f);
    
    m_velocity = velocity;
    m_active = true;
}

void Bullet::update(float dt) {
    if (!m_active) return;

    sf::Vector2f pos = m_sprite.getPosition();
    pos += m_velocity * dt;
    m_sprite.setPosition(pos);

    if (pos.y < -50.0f || pos.y > 2000.0f || pos.x < -50.0f || pos.x > 2000.0f) {
        m_active = false;
    }
}

void Bullet::render(sf::RenderWindow& window) {
    if (m_active) {
        window.draw(m_sprite);
    }
}

bool Bullet::isActive() const {
    return m_active;
}

void Bullet::setActive(bool active) {
    m_active = active;
}

sf::FloatRect Bullet::getBounds() const {
    return m_sprite.getGlobalBounds();
}

sf::Vector2f Bullet::getPosition() const {
    return m_sprite.getPosition();
}

} // namespace Game