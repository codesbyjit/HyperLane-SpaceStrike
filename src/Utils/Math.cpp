#include "../../include/Utils/Math.hpp"

namespace Utils {

float Math::length(const sf::Vector2f& v) {
    return std::sqrt(v.x * v.x + v.y * v.y);
}

sf::Vector2f Math::normalize(const sf::Vector2f& v) {
    float len = length(v);
    if (len > 0.0f) {
        return sf::Vector2f(v.x / len, v.y / len);
    }
    return sf::Vector2f(0.0f, 0.0f);
}

float Math::dot(const sf::Vector2f& a, const sf::Vector2f& b) {
    return a.x * b.x + a.y * b.y;
}

float Math::distance(const sf::Vector2f& a, const sf::Vector2f& b) {
    return length(b - a);
}

float Math::lerp(float a, float b, float t) {
    return a + (b - a) * t;
}

sf::Vector2f Math::lerp(const sf::Vector2f& a, const sf::Vector2f& b, float t) {
    return sf::Vector2f(lerp(a.x, b.x, t), lerp(a.y, b.y, t));
}

float Math::clamp(float value, float min, float max) {
    if (value < min) return min;
    if (value > max) return max;
    return value;
}

float Math::degToRad(float degrees) {
    return degrees * PI / 180.0f;
}

float Math::radToDeg(float radians) {
    return radians * 180.0f / PI;
}

} // namespace Utils