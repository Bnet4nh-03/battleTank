#include "MapEditor.hpp"

MapEditor::MapEditor() 
    : editMap(nullptr)
    , window(nullptr)
{
    data.selectedTileType = TileType::BRICK;
    data.mouseGridPos = Vector2i(0, 0);
    data.isDrawing = false;
    data.isErasing = false;
    data.cameraPosition = sf::Vector2f(0.f, 0.f);
    data.cameraSpeed = 200.f;
    data.gridVisible = true;
    data.gridAlpha = 100.f;
}

MapEditor::~MapEditor() {
}

bool MapEditor::initialize(const sf::Font& font, Map* map) {
    editMap = map;
    if (!editMap) return false;
    
    editMap->setEditorMode(true);
    setupPalette(font);
    setupUI(font);
    
    return true;
}

void MapEditor::setupPalette(const sf::Font& font) {
    // Create palette for tile types
    for (int i = 0; i < ui.PALETTE_SIZE; i++) {
        sf::RectangleShape paletteItem;
        paletteItem.setSize(sf::Vector2f(40.f, 40.f));
        paletteItem.setPosition(10.f + static_cast<float>(i * 50), 10.f);
        
        TileType type = static_cast<TileType>(i);
        paletteItem.setFillColor(getTileTypeColor(type));
        paletteItem.setOutlineThickness(2.f);
        paletteItem.setOutlineColor(sf::Color::White);
        
        ui.palette.push_back(paletteItem);
    }
    
    // Selected indicator
    ui.selectedIndicator.setSize(sf::Vector2f(44.f, 44.f));
    ui.selectedIndicator.setFillColor(sf::Color::Transparent);
    ui.selectedIndicator.setOutlineThickness(3.f);
    ui.selectedIndicator.setOutlineColor(sf::Color::Yellow);
    
    updatePaletteSelection();
}

void MapEditor::setupUI(const sf::Font& font) {
    // Instruction text
    ui.instructionText.setFont(font);
    ui.instructionText.setCharacterSize(14);
    ui.instructionText.setFillColor(sf::Color::White);
    ui.instructionText.setPosition(10.f, 70.f);
    ui.instructionText.setString(
        "Left Click: Place tile | Right Click: Erase\n"
        "1-6: Select tile type | G: Toggle grid\n"
        "C: Clear map | S: Save | L: Load | ESC: Exit"
    );
    
    // Tile info text
    ui.tileInfoText.setFont(font);
    ui.tileInfoText.setCharacterSize(16);
    ui.tileInfoText.setFillColor(sf::Color::Yellow);
    ui.tileInfoText.setPosition(static_cast<float>(WINDOW_WIDTH - 200), 10.f);
    
    // Grid cursor
    ui.gridCursor.setSize(sf::Vector2f(static_cast<float>(TILE_SIZE), static_cast<float>(TILE_SIZE)));
    ui.gridCursor.setFillColor(sf::Color::Transparent);
    ui.gridCursor.setOutlineThickness(2.f);
    ui.gridCursor.setOutlineColor(sf::Color::White);
    
    updateTileInfo();
}

void MapEditor::update(float deltaTime) {
    updateCamera(deltaTime);
    updateTileInfo();
}

void MapEditor::render(sf::RenderWindow& window) {
    this->window = &window;
    
    // Render map
    if (editMap) {
        editMap->render(window);
    }
    
    // Render grid if enabled
    if (data.gridVisible) {
        renderGrid(window);
    }
    
    // Render cursor
    renderCursor(window);
    
    // Render UI
    renderUI(window);
}

void MapEditor::handleEvent(const sf::Event& event) {
    switch (event.type) {
        case sf::Event::MouseButtonPressed:
        case sf::Event::MouseButtonReleased:
        case sf::Event::MouseMoved:
            handleMouseInput(event);
            break;
        case sf::Event::KeyPressed:
            handleKeyboardInput(event);
            break;
        default:
            break;
    }
}

void MapEditor::handleMouseInput(const sf::Event& event) {
    if (event.type == sf::Event::MouseMoved) {
        updateMousePosition(sf::Vector2i(event.mouseMove.x, event.mouseMove.y));
    }
    
    if (event.type == sf::Event::MouseButtonPressed) {
        if (event.mouseButton.button == sf::Mouse::Left) {
            data.isDrawing = true;
            placeTile();
        } else if (event.mouseButton.button == sf::Mouse::Right) {
            data.isErasing = true;
            eraseTile();
        }
    }
    
    if (event.type == sf::Event::MouseButtonReleased) {
        if (event.mouseButton.button == sf::Mouse::Left) {
            data.isDrawing = false;
        } else if (event.mouseButton.button == sf::Mouse::Right) {
            data.isErasing = false;
        }
    }
    
    // Continue drawing/erasing while mouse is held
    if (data.isDrawing) {
        placeTile();
    } else if (data.isErasing) {
        eraseTile();
    }
}

void MapEditor::handleKeyboardInput(const sf::Event& event) {
    sf::Keyboard::Key key = event.key.code;
    
    // Tile selection (1-6 keys)
    if (key >= sf::Keyboard::Num1 && key <= sf::Keyboard::Num6) {
        int index = key - sf::Keyboard::Num1;
        if (index < ui.PALETTE_SIZE) {
            selectTileType(index);
        }
    }
    
    switch (key) {
        case sf::Keyboard::G:
            toggleGrid();
            break;
        case sf::Keyboard::C:
            clearMap();
            break;
        case sf::Keyboard::S:
            saveMap();
            break;
        case sf::Keyboard::L:
            loadMap();
            break;
        case sf::Keyboard::N:
            newMap();
            break;
        default:
            break;
    }
}

void MapEditor::placeTile() {
    if (editMap && isValidGridPosition(data.mouseGridPos)) {
        editMap->setTile(data.mouseGridPos, data.selectedTileType);
    }
}

void MapEditor::eraseTile() {
    if (editMap && isValidGridPosition(data.mouseGridPos)) {
        editMap->setTile(data.mouseGridPos, TileType::EMPTY);
    }
}

void MapEditor::selectTileType(int index) {
    if (index >= 0 && index < ui.PALETTE_SIZE) {
        data.selectedTileType = static_cast<TileType>(index);
        updatePaletteSelection();
    }
}

void MapEditor::toggleGrid() {
    data.gridVisible = !data.gridVisible;
}

void MapEditor::clearMap() {
    if (editMap) {
        editMap->clear();
    }
}

void MapEditor::saveMap() {
    if (editMap) {
        editMap->saveToFile("custom_map.txt");
    }
}

void MapEditor::loadMap() {
    if (editMap) {
        editMap->loadFromFile("custom_map.txt");
    }
}

void MapEditor::newMap() {
    if (editMap) {
        editMap->clear();
        editMap->createBorder();
    }
}

void MapEditor::updateCamera(float deltaTime) {
    // Camera movement with WASD
    sf::Vector2f movement(0.f, 0.f);
    
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::W)) movement.y -= data.cameraSpeed * deltaTime;
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::S)) movement.y += data.cameraSpeed * deltaTime;
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::A)) movement.x -= data.cameraSpeed * deltaTime;
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::D)) movement.x += data.cameraSpeed * deltaTime;
    
    data.cameraPosition += movement;
}

void MapEditor::updateMousePosition(sf::Vector2i mousePos) {
    data.mouseGridPos = screenToGrid(mousePos);
}

Vector2i MapEditor::screenToGrid(sf::Vector2i screenPos) {
    return Vector2i(
        (screenPos.x + static_cast<int>(data.cameraPosition.x)) / TILE_SIZE,
        (screenPos.y + static_cast<int>(data.cameraPosition.y)) / TILE_SIZE
    );
}

sf::Vector2i MapEditor::gridToScreen(Vector2i gridPos) {
    return sf::Vector2i(
        gridPos.x * TILE_SIZE - static_cast<int>(data.cameraPosition.x),
        gridPos.y * TILE_SIZE - static_cast<int>(data.cameraPosition.y)
    );
}

void MapEditor::updatePaletteSelection() {
    int selectedIndex = static_cast<int>(data.selectedTileType);
    if (selectedIndex >= 0 && selectedIndex < ui.PALETTE_SIZE) {
        ui.selectedIndicator.setPosition(8.f + static_cast<float>(selectedIndex * 50), 8.f);
    }
}

void MapEditor::updateTileInfo() {
    std::string tileInfo = "Selected: " + getTileTypeName(data.selectedTileType) + 
                          "\nMouse: (" + std::to_string(data.mouseGridPos.x) + 
                          ", " + std::to_string(data.mouseGridPos.y) + ")";
    ui.tileInfoText.setString(tileInfo);
}

void MapEditor::renderGrid(sf::RenderWindow& window) {
    sf::Color gridColor(255, 255, 255, static_cast<sf::Uint8>(data.gridAlpha));
    
    // Vertical lines
    for (int x = 0; x <= MAP_WIDTH; x++) {
        sf::Vertex line[] = {
            sf::Vertex(sf::Vector2f(static_cast<float>(x * TILE_SIZE), 0.f), gridColor),
            sf::Vertex(sf::Vector2f(static_cast<float>(x * TILE_SIZE), static_cast<float>(MAP_HEIGHT * TILE_SIZE)), gridColor)
        };
        window.draw(line, 2, sf::Lines);
    }
    
    // Horizontal lines
    for (int y = 0; y <= MAP_HEIGHT; y++) {
        sf::Vertex line[] = {
            sf::Vertex(sf::Vector2f(0.f, static_cast<float>(y * TILE_SIZE)), gridColor),
            sf::Vertex(sf::Vector2f(static_cast<float>(MAP_WIDTH * TILE_SIZE), static_cast<float>(y * TILE_SIZE)), gridColor)
        };
        window.draw(line, 2, sf::Lines);
    }
}

void MapEditor::renderUI(sf::RenderWindow& window) {
    // Draw palette
    for (const auto& paletteItem : ui.palette) {
        window.draw(paletteItem);
    }
    
    // Draw selected indicator
    window.draw(ui.selectedIndicator);
    
    // Draw texts
    window.draw(ui.instructionText);
    window.draw(ui.tileInfoText);
}

void MapEditor::renderCursor(sf::RenderWindow& window) {
    if (isValidGridPosition(data.mouseGridPos)) {
        ui.gridCursor.setPosition(
            static_cast<float>(data.mouseGridPos.x * TILE_SIZE),
            static_cast<float>(data.mouseGridPos.y * TILE_SIZE)
        );
        window.draw(ui.gridCursor);
    }
}

sf::Color MapEditor::getTileTypeColor(TileType type) const {
    switch (type) {
        case TileType::EMPTY: return sf::Color::Black;
        case TileType::BRICK: return Colors::BRICK;
        case TileType::STEEL: return Colors::STEEL;
        case TileType::WATER: return Colors::WATER;
        case TileType::GRASS: return Colors::GRASS;
        case TileType::BASE:  return Colors::BASE;
        default: return sf::Color::Black;
    }
}

std::string MapEditor::getTileTypeName(TileType type) const {
    switch (type) {
        case TileType::EMPTY: return "Empty";
        case TileType::BRICK: return "Brick";
        case TileType::STEEL: return "Steel";
        case TileType::WATER: return "Water";
        case TileType::GRASS: return "Grass";
        case TileType::BASE:  return "Base";
        default: return "Unknown";
    }
}
