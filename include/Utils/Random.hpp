#ifndef UTILS_RANDOM_HPP
#define UTILS_RANDOM_HPP

#include <random>

namespace Utils {

class Random {
public:
    static void init();
    static int intRange(int min, int max);
    static float floatRange(float min, float max);
    static bool chance(float probability);

private:
    static std::mt19937 s_engine;
    static bool s_initialized;
};

} // namespace Utils

#endif // UTILS_RANDOM_HPP