#include "Common.hpp"
#include <ctime>
#include <iomanip>
#include <sstream>

sf::Vector2f directionToVector(Direction dir) {
    switch (dir) {
        case Direction::UP:    return sf::Vector2f(0.f, -1.f);
        case Direction::RIGHT: return sf::Vector2f(1.f, 0.f);
        case Direction::DOWN:  return sf::Vector2f(0.f, 1.f);
        case Direction::LEFT:  return sf::Vector2f(-1.f, 0.f);
        default:               return sf::Vector2f(0.f, 0.f);
    }
}

Direction vectorToDirection(sf::Vector2f vec) {
    if (std::abs(vec.x) > std::abs(vec.y)) {
        return (vec.x > 0.f) ? Direction::RIGHT : Direction::LEFT;
    } else {
        return (vec.y > 0.f) ? Direction::DOWN : Direction::UP;
    }
}

Vector2i worldToGrid(sf::Vector2f worldPos) {
    return Vector2i(
        static_cast<int>(worldPos.x / TILE_SIZE),
        static_cast<int>(worldPos.y / TILE_SIZE)
    );
}

sf::Vector2f gridToWorld(Vector2i gridPos) {
    return sf::Vector2f(
        static_cast<float>(gridPos.x * TILE_SIZE),
        static_cast<float>(gridPos.y * TILE_SIZE)
    );
}

float distance(sf::Vector2f a, sf::Vector2f b) {
    float dx = a.x - b.x;
    float dy = a.y - b.y;
    return std::sqrt(dx * dx + dy * dy);
}

bool isValidGridPosition(Vector2i pos) {
    return pos.x >= 0 && pos.x < MAP_WIDTH && 
           pos.y >= 0 && pos.y < MAP_HEIGHT;
}

std::string getCurrentDate() {
    std::time_t now = std::time(nullptr);
    std::tm* localTime = std::localtime(&now);
    
    std::ostringstream oss;
    oss << std::setfill('0') 
        << std::setw(2) << localTime->tm_mday << "/"
        << std::setw(2) << (localTime->tm_mon + 1) << "/"
        << (localTime->tm_year + 1900);
    
    return oss.str();
}
