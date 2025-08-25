#pragma once

#include "Common.hpp"

struct Tile {
    TileType type;
    sf::RectangleShape shape;
    bool isDestructible;
    bool isPassable;
    
    Tile() : type(TileType::EMPTY), isDestructible(false), isPassable(true) {}
    Tile(TileType t) : type(t), isDestructible(false), isPassable(true) {
        updateProperties();
    }
    
    void updateProperties() {
        switch (type) {
            case TileType::EMPTY:
                isPassable = true;
                isDestructible = false;
                break;
            case TileType::BRICK:
                isPassable = false;
                isDestructible = true;
                break;
            case TileType::STEEL:
                isPassable = false;
                isDestructible = false;
                break;
            case TileType::WATER:
                isPassable = false;
                isDestructible = false;
                break;
            case TileType::GRASS:
                isPassable = true;
                isDestructible = false;
                break;
            case TileType::BASE:
                isPassable = true;
                isDestructible = true;
                break;
        }
    }
};

struct MapData {
    std::vector<std::vector<Tile>> tiles;
    int width;
    int height;
    Vector2i basePosition;
    bool baseDestroyed;
    bool editorMode;
};

class Map {
public:
    Map();
    ~Map();
    
    bool initialize();
    void update(float deltaTime);
    void render(sf::RenderWindow& window);
    
    // Map operations
    void loadLevel(int levelNumber);
    void loadFromFile(const std::string& filename);
    void saveToFile(const std::string& filename);
    void generateRandomLevel(int difficulty);
    void clear();
    
    // Tile operations
    TileType getTile(int x, int y) const;
    TileType getTile(Vector2i pos) const { return getTile(pos.x, pos.y); }
    void setTile(int x, int y, TileType type);
    void setTile(Vector2i pos, TileType type) { setTile(pos.x, pos.y, type); }
    bool isPassable(int x, int y) const;
    bool isPassable(Vector2i pos) const { return isPassable(pos.x, pos.y); }
    bool isDestructible(int x, int y) const;
    bool isDestructible(Vector2i pos) const { return isDestructible(pos.x, pos.y); }
    void destroyTile(int x, int y);
    void destroyTile(Vector2i pos) { destroyTile(pos.x, pos.y); }
    
    // Collision detection
    bool checkCollision(const sf::FloatRect& bounds) const;
    bool checkPointCollision(sf::Vector2f point) const;
    bool canMoveTo(sf::Vector2f position, sf::Vector2f size) const;
    
    // Utility
    Vector2i worldToGrid(sf::Vector2f worldPos) const;
    sf::Vector2f gridToWorld(Vector2i gridPos) const;
    bool isValidGridPosition(Vector2i pos) const;
    
    // Base protection
    sf::Vector2f getBasePosition() const;
    bool isBaseDestroyed() const;
    void setBaseDestroyed(bool destroyed);
    
    // Editor mode
    void setEditorMode(bool enabled);
    bool isEditorMode() const;
    
    // Map generation
    void createBorder();
    void placeRandomWalls(float density);
    void placeBase();
    void ensurePlayerSpawnArea();
    void ensureEnemySpawnArea();
    
private:
    MapData data;
    
    // Visual
    void updateTileVisual(int x, int y);
    sf::Color getTileColor(TileType type) const;
    void setupTileShape(sf::RectangleShape& shape, TileType type, sf::Vector2f position);
    
    // Map generation helpers
    void generateMaze(int difficulty);
    void generateClusters(int difficulty);
    void generateSymmetric(int difficulty);
    void smoothMap();
    bool isAreaClear(Vector2i topLeft, Vector2i bottomRight) const;
    void clearArea(Vector2i topLeft, Vector2i bottomRight);
    
    // Predefined levels
    void loadPredefinedLevel(int levelNumber);
    void createLevel1();
    void createLevel2();
    void createLevel3();
    void createLevel4();
    void createLevel5();
};
