#include "../../include/Engine/Window.hpp"
#include <iostream>

namespace Engine {

Window::Window() {
}

Window::~Window() {
    if (m_window.isOpen()) {
        m_window.close();
    }
}

bool Window::create(unsigned int width, unsigned int height, const std::string& title) {
    m_window.create(sf::VideoMode(width, height), title, sf::Style::Default);
    
    if (!m_window.isOpen()) {
        std::cerr << "Error: Failed to create window" << std::endl;
        return false;
    }
    
    std::cout << "Window created: " << width << "x" << height << std::endl;
    return true;
}

void Window::close() {
    m_window.close();
}

bool Window::isOpen() const {
    return m_window.isOpen();
}

void Window::clear() {
    m_window.clear(sf::Color::Black);
}

void Window::display() {
    m_window.display();
}

void Window::setFramerateLimit(unsigned int limit) {
    m_window.setFramerateLimit(limit);
}

sf::RenderWindow& Window::getRenderWindow() {
    return m_window;
}

sf::Vector2u Window::getSize() const {
    return m_window.getSize();
}

} // namespace Engine