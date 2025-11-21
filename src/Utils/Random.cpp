#include "../../include/Utils/Random.hpp"

namespace Utils {

std::mt19937 Random::s_engine;
bool Random::s_initialized = false;

void Random::init() {
    if (!s_initialized) {
        std::random_device rd;
        s_engine.seed(rd());
        s_initialized = true;
    }
}

int Random::intRange(int min, int max) {
    if (!s_initialized) init();
    std::uniform_int_distribution<int> dist(min, max);
    return dist(s_engine);
}

float Random::floatRange(float min, float max) {
    if (!s_initialized) init();
    std::uniform_real_distribution<float> dist(min, max);
    return dist(s_engine);
}

bool Random::chance(float probability) {
    if (!s_initialized) init();
    std::uniform_real_distribution<float> dist(0.0f, 1.0f);
    return dist(s_engine) < probability;
}

} // namespace Utils