#ifndef GAME_BULLET_HPP
#define GAME_BULLET_HPP

#include <SFML/Graphics.hpp>

namespace Game {

class Bullet {
public:
    Bullet();
    ~Bullet();

    void init(const sf::Texture& texture, sf::Vector2f position, sf::Vector2f velocity);
    void update(float dt);
    void render(sf::RenderWindow& window);

    bool isActive() const;
    void setActive(bool active);
    sf::FloatRect getBounds() const;
    sf::Vector2f getPosition() const;

private:
    sf::Sprite m_sprite;
    sf::Vector2f m_velocity;
    bool m_active;
};

} // namespace Game

#endif // GAME_BULLET_HPP