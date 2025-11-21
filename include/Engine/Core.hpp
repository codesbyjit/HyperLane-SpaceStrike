#ifndef ENGINE_CORE_HPP
#define ENGINE_CORE_HPP

#include "Window.hpp"
#include "Input.hpp"
#include "Time.hpp"
#include <string>

namespace Engine {

class Core {
public:
    Core();
    ~Core();

    bool init(unsigned int width, unsigned int height, const std::string& title);
    void shutdown();

    void processEvents();
    bool isRunning() const;
    void quit();

    Window& getWindow();
    Input& getInput();
    Time& getTime();

private:
    Window m_window;
    Input m_input;
    Time m_time;
    bool m_running;
};

} // namespace Engine

#endif // ENGINE_CORE_HPP