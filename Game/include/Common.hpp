#pragma once

#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <iostream>
#include <vector>
#include <memory>
#include <string>
#include <fstream>
#include <algorithm>
#include <random>
#include <cmath>
#include <queue>
#include <map>
#include <set>

// Game constants
const int WINDOW_WIDTH = 800;
const int WINDOW_HEIGHT = 600;
const int TILE_SIZE = 32;
const int MAP_WIDTH = 25;
const int MAP_HEIGHT = 19;
const float TANK_SPEED = 100.0f;
const float BULLET_SPEED = 300.0f;

// Enums
enum class Direction {
    UP = 0,
    RIGHT = 1,
    DOWN = 2,
    LEFT = 3
};

enum class GameState {
    MENU,
    PLAYING_1P,
    PLAYING_2P,
    MAP_EDITOR,
    HIGH_SCORES,
    GAME_OVER,
    PAUSE
};

enum class TileType {
    EMPTY = 0,
    BRICK = 1,
    STEEL = 2,
    WATER = 3,
    GRASS = 4,
    BASE = 5
};

enum class TankType {
    PLAYER1,
    PLAYER2,
    ENEMY_BASIC,
    ENEMY_FAST,
    ENEMY_POWER,
    ENEMY_ARMOR
};

struct Vector2i {
    int x, y;
    Vector2i() : x(0), y(0) {}
    Vector2i(int x_, int y_) : x(x_), y(y_) {}
    bool operator==(const Vector2i& other) const { return x == other.x && y == other.y; }
    bool operator!=(const Vector2i& other) const { return !(*this == other); }
    bool operator<(const Vector2i& other) const { 
        if (x != other.x) return x < other.x;
        return y < other.y;
    }
};

struct GameConfig {
    int windowWidth = WINDOW_WIDTH;
    int windowHeight = WINDOW_HEIGHT;
    int mapWidth = MAP_WIDTH;
    int mapHeight = MAP_HEIGHT;
    float tankSpeed = TANK_SPEED;
    float bulletSpeed = BULLET_SPEED;
    bool soundEnabled = true;
    float soundVolume = 50.0f;
};

struct PlayerControls {
    sf::Keyboard::Key up;
    sf::Keyboard::Key down;
    sf::Keyboard::Key left;
    sf::Keyboard::Key right;
    sf::Keyboard::Key shoot;
};

struct ScoreEntry {
    std::string playerName;
    int score;
    int level;
    std::string date;
    
    ScoreEntry() : playerName("PLAYER"), score(0), level(1), date("") {}
    ScoreEntry(const std::string& name, int s, int l, const std::string& d) 
        : playerName(name), score(s), level(l), date(d) {}
};

// Utility functions
sf::Vector2f directionToVector(Direction dir);
Direction vectorToDirection(sf::Vector2f vec);
Vector2i worldToGrid(sf::Vector2f worldPos);
sf::Vector2f gridToWorld(Vector2i gridPos);
float distance(sf::Vector2f a, sf::Vector2f b);
bool isValidGridPosition(Vector2i pos);
std::string getCurrentDate();

// Color constants
namespace Colors {
    const sf::Color BACKGROUND = sf::Color::Black;
    const sf::Color BRICK = sf::Color(139, 69, 19);
    const sf::Color STEEL = sf::Color(128, 128, 128);
    const sf::Color WATER = sf::Color::Blue;
    const sf::Color GRASS = sf::Color::Green;
    const sf::Color BASE = sf::Color::Yellow;
    const sf::Color PLAYER1 = sf::Color::Green;
    const sf::Color PLAYER2 = sf::Color::Blue;
    const sf::Color ENEMY = sf::Color::Red;
    const sf::Color BULLET = sf::Color::White;
}
