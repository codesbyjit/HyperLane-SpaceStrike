#ifndef GAME_PLAYER_HPP
#define GAME_PLAYER_HPP

#include <SFML/Graphics.hpp>
#include <string>

namespace Engine {
    class Input;
}

namespace Game {

class Player {
public:
    Player();
    ~Player();

    bool loadAssets(const std::string& texturePath);
    void update(float dt, sf::Vector2u winSize, const Engine::Input& input);
    void render(sf::RenderWindow& window);

    sf::Vector2f getPosition() const;
    sf::FloatRect getBounds() const;
    bool wantsToShoot() const;
    void resetShoot();

private:
    sf::Texture m_texture;
    sf::Sprite m_sprite;
    float m_speed;
    bool m_wantsToShoot;
    float m_shootCooldown;
    float m_shootTimer;
};

} // namespace Game

#endif // GAME_PLAYER_HPP