#pragma once

#include "Common.hpp"

struct HighScoreData {
    std::vector<ScoreEntry> scores;
    std::string filename;
    bool visible;
    float animationTime;
    static const int MAX_SCORES = 10;
};

class HighScore {
public:
    HighScore();
    ~HighScore();
    
    bool initialize(const sf::Font& font);
    void render(sf::RenderWindow& window);
    
    // Score management
    bool isHighScore(int score) const;
    void addScore(const std::string& playerName, int score, int level);
    void addScore(int score, int level); // Uses default name
    std::vector<ScoreEntry> getTopScores(int count = 10) const;
    int getHighestScore() const;
    
    // File operations
    bool loadFromFile(const std::string& filename = "highscores.txt");
    bool saveToFile(const std::string& filename = "highscores.txt") const;
    
    // Display
    void setVisible(bool visible);
    bool isVisible() const;
    void update(float deltaTime);
    
    // Navigation
    void handleInput(sf::Keyboard::Key key);
    
private:
    HighScoreData data;
    
    // Visual components
    sf::Text titleText;
    std::vector<sf::Text> scoreTexts;
    sf::Text instructionText;
    sf::RectangleShape background;
    
    // Methods
    void sortScores();
    void updateDisplay();
    void setupTexts(const sf::Font& font);
    void parseScoreLine(const std::string& line, ScoreEntry& entry) const;
    std::string formatScoreEntry(const ScoreEntry& entry) const;
};
