#pragma once

#include "Common.hpp"
#include "Map.hpp"

struct EditorData {
    TileType selectedTileType;
    Vector2i mouseGridPos;
    bool isDrawing;
    bool isErasing;
    sf::Vector2f cameraPosition;
    float cameraSpeed;
    bool gridVisible;
    float gridAlpha;
};

struct EditorUI {
    std::vector<sf::RectangleShape> palette;
    sf::RectangleShape selectedIndicator;
    sf::Text instructionText;
    sf::Text tileInfoText;
    sf::RectangleShape gridCursor;
    static const int PALETTE_SIZE = 6;
};

class MapEditor {
public:
    MapEditor();
    ~MapEditor();
    
    bool initialize(const sf::Font& font, Map* map);
    void update(float deltaTime);
    void render(sf::RenderWindow& window);
    
    // Input handling
    void handleEvent(const sf::Event& event);
    void handleMouseInput(const sf::Event& event);
    void handleKeyboardInput(const sf::Event& event);
    
    // Editor operations
    void placeTile();
    void eraseTile();
    void selectTileType(int index);
    void toggleGrid();
    void clearMap();
    void fillArea(Vector2i start, Vector2i end, TileType type);
    
    // File operations
    void saveMap();
    void loadMap();
    void newMap();
    
    // Camera
    void updateCamera(float deltaTime);
    void resetCamera();
    
    // Utility
    void updateMousePosition(sf::Vector2i mousePos);
    Vector2i screenToGrid(sf::Vector2i screenPos);
    sf::Vector2i gridToScreen(Vector2i gridPos);
    
private:
    EditorData data;
    EditorUI ui;
    Map* editMap;
    sf::RenderWindow* window;
    
    // Setup functions
    void setupPalette(const sf::Font& font);
    void setupUI(const sf::Font& font);
    void updatePaletteSelection();
    void updateTileInfo();
    
    // Rendering helpers
    void renderGrid(sf::RenderWindow& window);
    void renderPalette(sf::RenderWindow& window);
    void renderUI(sf::RenderWindow& window);
    void renderCursor(sf::RenderWindow& window);
    
    // Utility
    sf::Color getTileTypeColor(TileType type) const;
    std::string getTileTypeName(TileType type) const;
};
