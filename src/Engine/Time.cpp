#include "../../include/Engine/Time.hpp"
#include <SFML/System/Time.hpp>

namespace Engine {

Time::Time()
    : m_deltaTime(0.0f)
    , m_fps(0.0f)
    , m_fpsUpdateTimer(0.0f)
    , m_frameCount(0) {
}

Time::~Time() {
}

void Time::update() {
    m_deltaTime = m_clock.restart().asSeconds();
    
    // Cap delta time to prevent huge jumps
    if (m_deltaTime > 0.1f) {
        m_deltaTime = 0.1f;
    }

    // Update FPS counter
    m_frameCount++;
    m_fpsUpdateTimer += m_deltaTime;
    
    if (m_fpsUpdateTimer >= 1.0f) {
        m_fps = static_cast<float>(m_frameCount) / m_fpsUpdateTimer;
        m_frameCount = 0;
        m_fpsUpdateTimer = 0.0f;
    }
}

float Time::getDeltaTime() const {
    return m_deltaTime;
}

float Time::getElapsedTime() const {
    return m_totalClock.getElapsedTime().asSeconds();
}

float Time::getFPS() const {
    return m_fps;
}

} // namespace Engine