#include <SFML/Graphics.hpp>
#include "include/Game/GameWorld.hpp"
#include "include/Engine/Input.hpp"
#include <iostream>

int main() {
    sf::RenderWindow window(sf::VideoMode(800, 600), "SFML Game", sf::Style::Default);
    window.setFramerateLimit(140);

    Engine::Input input;      // You already have this
    Game::GameWorld world;

    // Load all assets (4 args required)
    if (!world.loadAssets(
            "assets/space.jpg",
            "assets/player01.png",
            "assets/enemy01.png",
            "assets/bullet01.png"
        )) 
    {
        std::cerr << "Error: Failed to load game assets" << std::endl;
        return EXIT_FAILURE;
    }

    world.setScrollSpeed(150.0f);

    sf::Clock clock;

    while (window.isOpen()) {

        // Update input (your engine's input handler)
        input.update();

        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed)
                window.close();

            if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::Escape)
                window.close();
        }

        float dt = clock.restart().asSeconds();
        sf::Vector2u winSize = window.getSize();

        // ✔ FIXED: Pass your input object, not core.getInput()
        world.update(dt, winSize, input);

        window.clear(sf::Color::Black);
        world.render(window);
        window.display();
    }

    return EXIT_SUCCESS;
}
