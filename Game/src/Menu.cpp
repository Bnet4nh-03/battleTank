#include "Menu.hpp"

Menu::Menu() {
    data.selectedIndex = 0;
    data.visible = true;
    data.animationTime = 0.0f;
    data.normalColor = sf::Color::White;
    data.selectedColor = sf::Color::Yellow;
    data.titleColor = sf::Color::Red;
}

Menu::~Menu() {
}

bool Menu::initialize(const sf::Font& font) {
    // Setup background
    background.setSize(sf::Vector2f(static_cast<float>(WINDOW_WIDTH), static_cast<float>(WINDOW_HEIGHT)));
    background.setFillColor(Colors::BACKGROUND);
    
    // Setup title
    titleText.setFont(font);
    titleText.setString("BATTLE CITY");
    titleText.setCharacterSize(48);
    titleText.setFillColor(data.titleColor);
    titleText.setStyle(sf::Text::Bold);
    
    sf::FloatRect titleBounds = titleText.getLocalBounds();
    titleText.setPosition(
        (WINDOW_WIDTH - titleBounds.width) / 2.f,
        100.f
    );
    
    // Setup menu items
    setupMenuItems(font);
    
    return true;
}

void Menu::setupMenuItems(const sf::Font& font) {
    const std::vector<std::string> menuTexts = {
        "1 PLAYER (vs AI)",
        "2 PLAYERS (PvP)",
        "MAP EDITOR",
        "HIGH SCORES",
        "EXIT"
    };
    
    data.options.resize(static_cast<int>(Option::COUNT));
    
    for (int i = 0; i < static_cast<int>(Option::COUNT); i++) {
        data.options[i].text = menuTexts[i];
        data.options[i].displayText.setFont(font);
        data.options[i].displayText.setString(menuTexts[i]);
        data.options[i].displayText.setCharacterSize(24);
        data.options[i].displayText.setFillColor(data.normalColor);
        
        sf::FloatRect bounds = data.options[i].displayText.getLocalBounds();
        data.options[i].position = sf::Vector2f(
            (WINDOW_WIDTH - bounds.width) / 2.f,
            250.f + i * 60.f
        );
        data.options[i].displayText.setPosition(data.options[i].position);
        data.options[i].isSelected = (i == 0);
    }
    
    updateSelection();
}

void Menu::update(float deltaTime) {
    if (!data.visible) return;
    
    data.animationTime += deltaTime;
    animateSelection(deltaTime);
}

void Menu::animateSelection(float deltaTime) {
    // Pulsing effect for selected item
    float pulse = (std::sin(data.animationTime * 3.0f) + 1.0f) * 0.5f;
    sf::Uint8 alpha = static_cast<sf::Uint8>(155 + pulse * 100);
    
    sf::Color pulseColor = data.selectedColor;
    pulseColor.a = alpha;
    
    if (data.selectedIndex >= 0 && data.selectedIndex < data.options.size()) {
        data.options[data.selectedIndex].displayText.setFillColor(pulseColor);
    }
}

void Menu::render(sf::RenderWindow& window) {
    if (!data.visible) return;
    
    window.draw(background);
    window.draw(titleText);
    
    for (const auto& option : data.options) {
        window.draw(option.displayText);
    }
}

void Menu::handleInput(sf::Keyboard::Key key) {
    if (!data.visible) return;
    
    switch (key) {
        case sf::Keyboard::Up:
        case sf::Keyboard::W:
            moveUp();
            break;
        case sf::Keyboard::Down:
        case sf::Keyboard::S:
            moveDown();
            break;
        default:
            break;
    }
}

void Menu::moveUp() {
    data.selectedIndex = (data.selectedIndex - 1 + static_cast<int>(Option::COUNT)) % static_cast<int>(Option::COUNT);
    updateSelection();
}

void Menu::moveDown() {
    data.selectedIndex = (data.selectedIndex + 1) % static_cast<int>(Option::COUNT);
    updateSelection();
}

Menu::Option Menu::getSelectedOption() const {
    return static_cast<Option>(data.selectedIndex);
}

void Menu::setVisible(bool visible) {
    data.visible = visible;
}

bool Menu::isVisible() const {
    return data.visible;
}

void Menu::updateSelection() {
    for (int i = 0; i < data.options.size(); i++) {
        data.options[i].isSelected = (i == data.selectedIndex);
        
        if (data.options[i].isSelected) {
            data.options[i].displayText.setFillColor(data.selectedColor);
        } else {
            data.options[i].displayText.setFillColor(data.normalColor);
        }
    }
}
