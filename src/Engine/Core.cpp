#include <SFML/Graphics.hpp>
#include "../../include/Engine/Core.hpp"
#include <iostream>

namespace Engine {

Core::Core()
    : m_running(false) {
}

Core::~Core() {
    shutdown();
}

bool Core::init(unsigned int width, unsigned int height, const std::string& title) {
    if (!m_window.create(width, height, title)) {
        return false;
    }
    
    m_window.setFramerateLimit(60);
    m_running = true;
    
    std::cout << "Engine initialized successfully" << std::endl;
    return true;
}

void Core::shutdown() {
    m_window.close();
    m_running = false;
    std::cout << "Engine shutdown complete" << std::endl;
}

void Core::processEvents() {
    sf::Event event;
    while (m_window.getRenderWindow().pollEvent(event)) {
        if (event.type == sf::Event::Closed) {
            m_running = false;
        }
        if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::Escape) {
            m_running = false;
        }
    }
}

bool Core::isRunning() const {
    return m_running && m_window.isOpen();
}

void Core::quit() {
    m_running = false;
}

Window& Core::getWindow() {
    return m_window;
}

Input& Core::getInput() {
    return m_input;
}

Time& Core::getTime() {
    return m_time;
}

} // namespace Engine