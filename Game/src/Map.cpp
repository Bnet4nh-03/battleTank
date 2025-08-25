#include "Map.hpp"

Map::Map() {
    data.width = MAP_WIDTH;
    data.height = MAP_HEIGHT;
    data.basePosition = Vector2i(MAP_WIDTH / 2, MAP_HEIGHT - 2);
    data.baseDestroyed = false;
    data.editorMode = false;
    
    data.tiles.resize(data.height);
    for (int y = 0; y < data.height; y++) {
        data.tiles[y].resize(data.width);
        for (int x = 0; x < data.width; x++) {
            data.tiles[y][x] = Tile(TileType::EMPTY);
        }
    }
}

Map::~Map() {
}

bool Map::initialize() {
    // Initialize tile shapes
    for (int y = 0; y < data.height; y++) {
        for (int x = 0; x < data.width; x++) {
            updateTileVisual(x, y);
        }
    }
    
    return true;
}

void Map::update(float deltaTime) {
    // Map doesn't need regular updates for now
    (void)deltaTime; // Suppress unused parameter warning
}

void Map::render(sf::RenderWindow& window) {
    for (int y = 0; y < data.height; y++) {
        for (int x = 0; x < data.width; x++) {
            if (data.tiles[y][x].type != TileType::EMPTY) {
                window.draw(data.tiles[y][x].shape);
            }
        }
    }
}

void Map::loadLevel(int levelNumber) {
    clear();
    
    if (levelNumber <= 5) {
        loadPredefinedLevel(levelNumber);
    } else {
        generateRandomLevel(levelNumber);
    }
    
    // Update all tile visuals
    for (int y = 0; y < data.height; y++) {
        for (int x = 0; x < data.width; x++) {
            updateTileVisual(x, y);
        }
    }
}

void Map::loadFromFile(const std::string& filename) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        std::cout << "Could not open map file: " << filename << std::endl;
        return;
    }
    
    clear();
    
    std::string line;
    int y = 0;
    while (std::getline(file, line) && y < data.height) {
        for (int x = 0; x < std::min(static_cast<int>(line.length()), data.width); x++) {
            char c = line[x];
            TileType type = TileType::EMPTY;
            
            switch (c) {
                case '0': type = TileType::EMPTY; break;
                case '1': type = TileType::BRICK; break;
                case '2': type = TileType::STEEL; break;
                case '3': type = TileType::WATER; break;
                case '4': type = TileType::GRASS; break;
                case '5': type = TileType::BASE; break;
                default: type = TileType::EMPTY; break;
            }
            
            setTile(x, y, type);
        }
        y++;
    }
    
    file.close();
}

void Map::saveToFile(const std::string& filename) {
    std::ofstream file(filename);
    if (!file.is_open()) {
        std::cout << "Could not create map file: " << filename << std::endl;
        return;
    }
    
    for (int y = 0; y < data.height; y++) {
        for (int x = 0; x < data.width; x++) {
            file << static_cast<int>(data.tiles[y][x].type);
        }
        file << std::endl;
    }
    
    file.close();
    std::cout << "Map saved to: " << filename << std::endl;
}

void Map::generateRandomLevel(int difficulty) {
    clear();
    createBorder();
    
    // Choose generation method based on difficulty
    switch (difficulty % 3) {
        case 0:
            generateMaze(difficulty);
            break;
        case 1:
            generateClusters(difficulty);
            break;
        case 2:
            generateSymmetric(difficulty);
            break;
    }
    
    placeBase();
    ensurePlayerSpawnArea();
    ensureEnemySpawnArea();
}

void Map::clear() {
    for (int y = 0; y < data.height; y++) {
        for (int x = 0; x < data.width; x++) {
            data.tiles[y][x] = Tile(TileType::EMPTY);
        }
    }
    data.baseDestroyed = false;
}

TileType Map::getTile(int x, int y) const {
    if (x < 0 || x >= data.width || y < 0 || y >= data.height) {
        return TileType::STEEL; // Out of bounds is treated as steel wall
    }
    return data.tiles[y][x].type;
}

void Map::setTile(int x, int y, TileType type) {
    if (x < 0 || x >= data.width || y < 0 || y >= data.height) return;
    
    data.tiles[y][x] = Tile(type);
    updateTileVisual(x, y);
}

bool Map::isPassable(int x, int y) const {
    if (x < 0 || x >= data.width || y < 0 || y >= data.height) return false;
    return data.tiles[y][x].isPassable;
}

bool Map::isDestructible(int x, int y) const {
    if (x < 0 || x >= data.width || y < 0 || y >= data.height) return false;
    return data.tiles[y][x].isDestructible;
}

void Map::destroyTile(int x, int y) {
    if (isDestructible(x, y)) {
        if (getTile(x, y) == TileType::BASE) {
            data.baseDestroyed = true;
        }
        setTile(x, y, TileType::EMPTY);
    }
}

bool Map::checkCollision(const sf::FloatRect& bounds) const {
    // Convert bounds to grid coordinates
    int startX = static_cast<int>(bounds.left / TILE_SIZE);
    int startY = static_cast<int>(bounds.top / TILE_SIZE);
    int endX = static_cast<int>((bounds.left + bounds.width) / TILE_SIZE);
    int endY = static_cast<int>((bounds.top + bounds.height) / TILE_SIZE);
    
    for (int y = startY; y <= endY; y++) {
        for (int x = startX; x <= endX; x++) {
            if (!isPassable(x, y)) {
                return true;
            }
        }
    }
    
    return false;
}

bool Map::checkPointCollision(sf::Vector2f point) const {
    Vector2i gridPos = worldToGrid(point);
    return !isPassable(gridPos.x, gridPos.y);
}

bool Map::canMoveTo(sf::Vector2f position, sf::Vector2f size) const {
    sf::FloatRect bounds(position.x - size.x/2.f, position.y - size.y/2.f, size.x, size.y);
    return !checkCollision(bounds);
}

Vector2i Map::worldToGrid(sf::Vector2f worldPos) const {
    return ::worldToGrid(worldPos);
}

sf::Vector2f Map::gridToWorld(Vector2i gridPos) const {
    return ::gridToWorld(gridPos);
}

bool Map::isValidGridPosition(Vector2i pos) const {
    return ::isValidGridPosition(pos);
}

sf::Vector2f Map::getBasePosition() const {
    return gridToWorld(data.basePosition);
}

bool Map::isBaseDestroyed() const {
    return data.baseDestroyed;
}

void Map::setBaseDestroyed(bool destroyed) {
    data.baseDestroyed = destroyed;
}

void Map::setEditorMode(bool enabled) {
    data.editorMode = enabled;
}

bool Map::isEditorMode() const {
    return data.editorMode;
}

void Map::updateTileVisual(int x, int y) {
    Tile& tile = data.tiles[y][x];
    sf::Vector2f position(static_cast<float>(x * TILE_SIZE), static_cast<float>(y * TILE_SIZE));
    
    setupTileShape(tile.shape, tile.type, position);
}

sf::Color Map::getTileColor(TileType type) const {
    switch (type) {
        case TileType::EMPTY: return sf::Color::Transparent;
        case TileType::BRICK: return Colors::BRICK;
        case TileType::STEEL: return Colors::STEEL;
        case TileType::WATER: return Colors::WATER;
        case TileType::GRASS: return Colors::GRASS;
        case TileType::BASE:  return Colors::BASE;
        default: return sf::Color::Transparent;
    }
}

void Map::setupTileShape(sf::RectangleShape& shape, TileType type, sf::Vector2f position) {
    shape.setSize(sf::Vector2f(static_cast<float>(TILE_SIZE), static_cast<float>(TILE_SIZE)));
    shape.setPosition(position);
    shape.setFillColor(getTileColor(type));

    if (type == TileType::STEEL) {
        shape.setOutlineThickness(1.f);
        shape.setOutlineColor(sf::Color::White);
    } else {
        shape.setOutlineThickness(0.f);
    }
}

void Map::createBorder() {
    // Create steel border around the map
    for (int x = 0; x < data.width; x++) {
        setTile(x, 0, TileType::STEEL);
        setTile(x, data.height - 1, TileType::STEEL);
    }
    for (int y = 0; y < data.height; y++) {
        setTile(0, y, TileType::STEEL);
        setTile(data.width - 1, y, TileType::STEEL);
    }
}

void Map::placeRandomWalls(float density) {
    for (int y = 2; y < data.height - 2; y++) {
        for (int x = 2; x < data.width - 2; x++) {
            if (data.tiles[y][x].type == TileType::EMPTY) {
                if ((rand() % 100) < (density * 100.f)) {
                    TileType wallType = (rand() % 4 == 0) ? TileType::STEEL : TileType::BRICK;
                    setTile(x, y, wallType);
                }
            }
        }
    }
}

void Map::placeBase() {
    setTile(data.basePosition.x, data.basePosition.y, TileType::BASE);

    // Protect base with brick walls
    for (int dy = -1; dy <= 1; dy++) {
        for (int dx = -1; dx <= 1; dx++) {
            if (dx == 0 && dy == 0) continue; // Skip base tile itself

            int x = data.basePosition.x + dx;
            int y = data.basePosition.y + dy;

            if (isValidGridPosition(Vector2i(x, y)) && data.tiles[y][x].type == TileType::EMPTY) {
                setTile(x, y, TileType::BRICK);
            }
        }
    }
}

void Map::ensurePlayerSpawnArea() {
    // Clear area around player spawn points
    clearArea(Vector2i(1, data.height - 3), Vector2i(5, data.height - 1));
}

void Map::ensureEnemySpawnArea() {
    // Clear area around enemy spawn points
    clearArea(Vector2i(1, 1), Vector2i(5, 3));
    clearArea(Vector2i(data.width/2 - 2, 1), Vector2i(data.width/2 + 2, 3));
    clearArea(Vector2i(data.width - 5, 1), Vector2i(data.width - 1, 3));
}

void Map::generateMaze(int difficulty) {
    // Simple maze generation
    placeRandomWalls(0.3f + static_cast<float>(difficulty) * 0.05f);
}

void Map::generateClusters(int difficulty) {
    // Generate clusters of walls
    int numClusters = 5 + difficulty;

    for (int i = 0; i < numClusters; i++) {
        int centerX = 3 + rand() % (data.width - 6);
        int centerY = 3 + rand() % (data.height - 6);
        int size = 2 + rand() % 3;

        for (int dy = -size; dy <= size; dy++) {
            for (int dx = -size; dx <= size; dx++) {
                int x = centerX + dx;
                int y = centerY + dy;

                if (isValidGridPosition(Vector2i(x, y)) &&
                    data.tiles[y][x].type == TileType::EMPTY &&
                    (rand() % 100) < 70) {

                    TileType wallType = (rand() % 3 == 0) ? TileType::STEEL : TileType::BRICK;
                    setTile(x, y, wallType);
                }
            }
        }
    }
}

void Map::generateSymmetric(int difficulty) {
    // Generate symmetric patterns
    for (int y = 2; y < data.height / 2; y++) {
        for (int x = 2; x < data.width - 2; x++) {
            if ((rand() % 100) < (20 + difficulty * 5)) {
                TileType wallType = (rand() % 4 == 0) ? TileType::STEEL : TileType::BRICK;
                setTile(x, y, wallType);
                setTile(x, data.height - 1 - y, wallType); // Mirror vertically
            }
        }
    }
}

bool Map::isAreaClear(Vector2i topLeft, Vector2i bottomRight) const {
    for (int y = topLeft.y; y <= bottomRight.y; y++) {
        for (int x = topLeft.x; x <= bottomRight.x; x++) {
            if (data.tiles[y][x].type != TileType::EMPTY) {
                return false;
            }
        }
    }
    return true;
}

void Map::clearArea(Vector2i topLeft, Vector2i bottomRight) {
    for (int y = topLeft.y; y <= bottomRight.y; y++) {
        for (int x = topLeft.x; x <= bottomRight.x; x++) {
            if (isValidGridPosition(Vector2i(x, y))) {
                setTile(x, y, TileType::EMPTY);
            }
        }
    }
}

void Map::loadPredefinedLevel(int levelNumber) {
    switch (levelNumber) {
        case 1: createLevel1(); break;
        case 2: createLevel2(); break;
        case 3: createLevel3(); break;
        case 4: createLevel4(); break;
        case 5: createLevel5(); break;
        default: generateRandomLevel(levelNumber); break;
    }
}

void Map::createLevel1() {
    createBorder();

    // Simple level with scattered brick walls
    for (int i = 0; i < 20; i++) {
        int x = 3 + rand() % (data.width - 6);
        int y = 3 + rand() % (data.height - 6);
        setTile(x, y, TileType::BRICK);
    }

    placeBase();
    ensurePlayerSpawnArea();
    ensureEnemySpawnArea();
}

void Map::createLevel2() {
    createBorder();

    // Cross pattern
    int centerX = data.width / 2;
    int centerY = data.height / 2;

    for (int i = 3; i < data.width - 3; i++) {
        setTile(i, centerY, TileType::BRICK);
    }
    for (int i = 3; i < data.height - 3; i++) {
        setTile(centerX, i, TileType::BRICK);
    }

    placeBase();
    ensurePlayerSpawnArea();
    ensureEnemySpawnArea();
}

void Map::createLevel3() {
    createBorder();
    generateClusters(3);
    placeBase();
    ensurePlayerSpawnArea();
    ensureEnemySpawnArea();
}

void Map::createLevel4() {
    createBorder();
    generateMaze(4);
    placeBase();
    ensurePlayerSpawnArea();
    ensureEnemySpawnArea();
}

void Map::createLevel5() {
    createBorder();
    generateSymmetric(5);
    placeBase();
    ensurePlayerSpawnArea();
    ensureEnemySpawnArea();
}
