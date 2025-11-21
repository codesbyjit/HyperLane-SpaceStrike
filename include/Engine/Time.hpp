#ifndef ENGINE_TIME_HPP
#define ENGINE_TIME_HPP

#include <SFML/System/Clock.hpp>

namespace Engine {

class Time {
public:
    Time();
    ~Time();

    void update();
    float getDeltaTime() const;
    float getElapsedTime() const;
    float getFPS() const;

private:
    sf::Clock m_clock;
    sf::Clock m_totalClock;
    float m_deltaTime;
    float m_fps;
    float m_fpsUpdateTimer;
    int m_frameCount;
};

} // namespace Engine

#endif // ENGINE_TIME_HPP