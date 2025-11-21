#ifndef UTILS_MATH_HPP
#define UTILS_MATH_HPP

#include <SFML/System/Vector2.hpp>
#include <cmath>

namespace Utils {

class Math {
public:
    static float length(const sf::Vector2f& v);
    static sf::Vector2f normalize(const sf::Vector2f& v);
    static float dot(const sf::Vector2f& a, const sf::Vector2f& b);
    static float distance(const sf::Vector2f& a, const sf::Vector2f& b);
    static float lerp(float a, float b, float t);
    static sf::Vector2f lerp(const sf::Vector2f& a, const sf::Vector2f& b, float t);
    static float clamp(float value, float min, float max);
    static constexpr float PI = 3.14159265358979323846f;
    static float degToRad(float degrees);
    static float radToDeg(float radians);
};

} // namespace Utils

#endif // UTILS_MATH_HPP