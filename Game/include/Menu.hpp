#pragma once

#include "Common.hpp"

struct MenuOption {
    std::string text;
    sf::Text displayText;
    sf::Vector2f position;
    bool isSelected;
    
    MenuOption() : text(""), position(0.f, 0.f), isSelected(false) {}
    MenuOption(const std::string& t, sf::Vector2f pos) 
        : text(t), position(pos), isSelected(false) {}
};

struct MenuData {
    std::vector<MenuOption> options;
    int selectedIndex;
    bool visible;
    float animationTime;
    sf::Color normalColor;
    sf::Color selectedColor;
    sf::Color titleColor;
};

class Menu {
public:
    enum class Option {
        SINGLE_PLAYER = 0,
        TWO_PLAYERS = 1,
        MAP_EDITOR = 2,
        HIGH_SCORES = 3,
        EXIT = 4,
        COUNT = 5
    };
    
    Menu();
    ~Menu();
    
    bool initialize(const sf::Font& font);
    void update(float deltaTime);
    void render(sf::RenderWindow& window);
    
    void handleInput(sf::Keyboard::Key key);
    void moveUp();
    void moveDown();
    Option getSelectedOption() const;
    
    void setVisible(bool visible);
    bool isVisible() const;
    
private:
    MenuData data;
    sf::Text titleText;
    sf::RectangleShape background;
    
    void updateSelection();
    void setupMenuItems(const sf::Font& font);
    void animateSelection(float deltaTime);
};
