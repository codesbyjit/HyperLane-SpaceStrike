#ifndef GAME_GAMEWORLD_HPP
#define GAME_GAMEWORLD_HPP

#include <SFML/Graphics.hpp>
#include "Player.hpp"
#include "Enemy.hpp"
#include "Bullet.hpp"
#include <vector>
#include <string>

namespace Engine {
    class Input;
}

namespace Game {

class GameWorld {
public:
    GameWorld();
    ~GameWorld();

    bool loadAssets(const std::string& backgroundPath, const std::string& playerPath,
                    const std::string& enemyPath, const std::string& bulletPath);
    void update(float dt, sf::Vector2u winSize, const Engine::Input& input);
    void render(sf::RenderWindow& window);

    void setScrollSpeed(float speed);
    int getScore() const;

private:
    void scaleBackground(sf::Vector2u winSize);
    void spawnEnemy(sf::Vector2u winSize);
    void spawnBullet(sf::Vector2f position);
    void checkCollisions();

    sf::Texture m_backgroundTexture;
    sf::Sprite m_backgroundSprite1;
    sf::Sprite m_backgroundSprite2;

    sf::Texture m_enemyTexture;
    sf::Texture m_bulletTexture;

    float m_scrollSpeed;
    float m_scrollOffset;
    float m_scaledHeight;

    float m_enemySpawnTimer;
    float m_enemySpawnInterval;

    Player m_player;
    std::vector<Enemy> m_enemies;
    std::vector<Bullet> m_bullets;

    int m_score;
};

} // namespace Game

#endif // GAME_GAMEWORLD_HPP