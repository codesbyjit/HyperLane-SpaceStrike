#ifndef ENGINE_INPUT_HPP
#define ENGINE_INPUT_HPP

#include <SFML/Window/Keyboard.hpp>
#include <unordered_map>

namespace Engine {

class Input {
public:
    Input();
    ~Input();

    void update();

    bool isKeyPressed(sf::Keyboard::Key key) const;
    bool isKeyJustPressed(sf::Keyboard::Key key) const;
    bool isKeyReleased(sf::Keyboard::Key key) const;

private:
    std::unordered_map<int, bool> m_currentKeys;
    std::unordered_map<int, bool> m_previousKeys;
};

} // namespace Engine

#endif // ENGINE_INPUT_HPP