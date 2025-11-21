#ifndef ENGINE_WINDOW_HPP
#define ENGINE_WINDOW_HPP

#include <SFML/Graphics/RenderWindow.hpp>
#include <string>

namespace Engine {

class Window {
public:
    Window();
    ~Window();

    bool create(unsigned int width, unsigned int height, const std::string& title);
    void close();
    bool isOpen() const;
    void clear();
    void display();
    void setFramerateLimit(unsigned int limit);

    sf::RenderWindow& getRenderWindow();
    sf::Vector2u getSize() const;

private:
    sf::RenderWindow m_window;
};

} // namespace Engine

#endif // ENGINE_WINDOW_HPP