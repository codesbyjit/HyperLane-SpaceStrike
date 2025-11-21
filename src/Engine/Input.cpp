#include "../../include/Engine/Input.hpp"

namespace Engine {

Input::Input() {
}

Input::~Input() {
}

void Input::update() {
    m_previousKeys = m_currentKeys;

    static const sf::Keyboard::Key keysToCheck[] = {
        sf::Keyboard::W, sf::Keyboard::A, sf::Keyboard::S, sf::Keyboard::D,
        sf::Keyboard::Up, sf::Keyboard::Down, sf::Keyboard::Left, sf::Keyboard::Right,
        sf::Keyboard::Space, sf::Keyboard::Escape, sf::Keyboard::Enter,
        sf::Keyboard::LShift, sf::Keyboard::RShift, sf::Keyboard::LControl
    };

    for (auto key : keysToCheck) {
        m_currentKeys[static_cast<int>(key)] = sf::Keyboard::isKeyPressed(key);
    }
}

bool Input::isKeyPressed(sf::Keyboard::Key key) const {
    auto it = m_currentKeys.find(static_cast<int>(key));
    if (it != m_currentKeys.end()) {
        return it->second;
    }
    return false;
}

bool Input::isKeyJustPressed(sf::Keyboard::Key key) const {
    int k = static_cast<int>(key);
    auto curr = m_currentKeys.find(k);
    auto prev = m_previousKeys.find(k);

    bool currentlyPressed = (curr != m_currentKeys.end()) && curr->second;
    bool previouslyPressed = (prev != m_previousKeys.end()) && prev->second;

    return currentlyPressed && !previouslyPressed;
}

bool Input::isKeyReleased(sf::Keyboard::Key key) const {
    int k = static_cast<int>(key);
    auto curr = m_currentKeys.find(k);
    auto prev = m_previousKeys.find(k);

    bool currentlyPressed = (curr != m_currentKeys.end()) && curr->second;
    bool previouslyPressed = (prev != m_previousKeys.end()) && prev->second;

    return !currentlyPressed && previouslyPressed;
}

} // namespace Engine