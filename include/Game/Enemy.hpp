#ifndef GAME_ENEMY_HPP
#define GAME_ENEMY_HPP

#include <SFML/Graphics.hpp>

namespace Game {

class Enemy {
public:
    Enemy();
    ~Enemy();

    void init(const sf::Texture& texture, sf::Vector2f position);
    void update(float dt, sf::Vector2u winSize);
    void render(sf::RenderWindow& window);

    bool isActive() const;
    void setActive(bool active);
    sf::FloatRect getBounds() const;
    sf::Vector2f getPosition() const;
    void setPosition(sf::Vector2f position);

private:
    sf::Sprite m_sprite;
    float m_speed;
    bool m_active;
};

} // namespace Game

#endif // GAME_ENEMY_HPP