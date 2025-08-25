#include "HighScore.hpp"
#include <sstream>
#include <iomanip>

HighScore::HighScore() {
    data.filename = "highscores.txt";
    data.visible = false;
    data.animationTime = 0.0f;
}

HighScore::~HighScore() {
}

bool HighScore::initialize(const sf::Font& font) {
    setupTexts(font);
    return true;
}

void HighScore::setupTexts(const sf::Font& font) {
    // Background
    background.setSize(sf::Vector2f(static_cast<float>(WINDOW_WIDTH), static_cast<float>(WINDOW_HEIGHT)));
    background.setFillColor(Colors::BACKGROUND);
    
    // Title
    titleText.setFont(font);
    titleText.setString("HIGH SCORES");
    titleText.setCharacterSize(36);
    titleText.setFillColor(sf::Color::Yellow);
    titleText.setStyle(sf::Text::Bold);
    
    sf::FloatRect titleBounds = titleText.getLocalBounds();
    titleText.setPosition(
        (WINDOW_WIDTH - titleBounds.width) / 2.f,
        50.f
    );
    
    // Instructions
    instructionText.setFont(font);
    instructionText.setString("Press ESC to return to menu");
    instructionText.setCharacterSize(16);
    instructionText.setFillColor(sf::Color::White);
    
    sf::FloatRect instrBounds = instructionText.getLocalBounds();
    instructionText.setPosition(
        (WINDOW_WIDTH - instrBounds.width) / 2.f,
        static_cast<float>(WINDOW_HEIGHT - 50)
    );
    
    // Score texts
    scoreTexts.resize(data.MAX_SCORES);
    for (int i = 0; i < data.MAX_SCORES; i++) {
        scoreTexts[i].setFont(font);
        scoreTexts[i].setCharacterSize(20);
        scoreTexts[i].setFillColor(sf::Color::White);
        scoreTexts[i].setPosition(100.f, 120.f + static_cast<float>(i * 30));
    }
    
    updateDisplay();
}

void HighScore::render(sf::RenderWindow& window) {
    if (!data.visible) return;
    
    window.draw(background);
    window.draw(titleText);
    window.draw(instructionText);
    
    for (const auto& scoreText : scoreTexts) {
        window.draw(scoreText);
    }
}

bool HighScore::isHighScore(int score) const {
    if (data.scores.size() < data.MAX_SCORES) return true;
    
    return score > data.scores.back().score;
}

void HighScore::addScore(const std::string& playerName, int score, int level) {
    ScoreEntry entry(playerName, score, level, getCurrentDate());
    data.scores.push_back(entry);
    
    sortScores();
    
    // Keep only top scores
    if (data.scores.size() > data.MAX_SCORES) {
        data.scores.resize(data.MAX_SCORES);
    }
    
    updateDisplay();
}

void HighScore::addScore(int score, int level) {
    addScore("PLAYER", score, level);
}

std::vector<ScoreEntry> HighScore::getTopScores(int count) const {
    std::vector<ScoreEntry> topScores;
    int numScores = std::min(count, static_cast<int>(data.scores.size()));
    
    for (int i = 0; i < numScores; i++) {
        topScores.push_back(data.scores[i]);
    }
    
    return topScores;
}

int HighScore::getHighestScore() const {
    if (data.scores.empty()) return 0;
    return data.scores[0].score;
}

bool HighScore::loadFromFile(const std::string& filename) {
    data.filename = filename;
    data.scores.clear();
    
    std::ifstream file(filename);
    if (!file.is_open()) {
        std::cout << "High score file not found. Starting with empty scores." << std::endl;
        return false;
    }
    
    std::string line;
    while (std::getline(file, line) && data.scores.size() < data.MAX_SCORES) {
        ScoreEntry entry;
        parseScoreLine(line, entry);
        if (entry.score > 0) {
            data.scores.push_back(entry);
        }
    }
    
    file.close();
    sortScores();
    updateDisplay();
    
    std::cout << "Loaded " << data.scores.size() << " high scores." << std::endl;
    return true;
}

bool HighScore::saveToFile(const std::string& filename) const {
    std::string saveFilename = filename.empty() ? data.filename : filename;
    std::ofstream file(saveFilename);
    if (!file.is_open()) {
        std::cerr << "Failed to save high scores to " << saveFilename << std::endl;
        return false;
    }
    
    for (const auto& entry : data.scores) {
        file << formatScoreEntry(entry) << std::endl;
    }
    
    file.close();
    std::cout << "Saved " << data.scores.size() << " high scores." << std::endl;
    return true;
}

void HighScore::setVisible(bool visible) {
    data.visible = visible;
}

bool HighScore::isVisible() const {
    return data.visible;
}

void HighScore::update(float deltaTime) {
    if (!data.visible) return;
    
    data.animationTime += deltaTime;
    
    // Animate title color
    float hue = std::fmod(data.animationTime * 60.0f, 360.0f);
    sf::Uint8 r = static_cast<sf::Uint8>(127 + 127 * std::sin(hue * 3.14159f / 180.0f));
    sf::Uint8 g = static_cast<sf::Uint8>(127 + 127 * std::sin((hue + 120.f) * 3.14159f / 180.0f));
    sf::Uint8 b = static_cast<sf::Uint8>(127 + 127 * std::sin((hue + 240.f) * 3.14159f / 180.0f));
    
    titleText.setFillColor(sf::Color(r, g, b));
}

void HighScore::handleInput(sf::Keyboard::Key key) {
    // Currently no special input handling needed
    (void)key; // Suppress unused parameter warning
}

void HighScore::sortScores() {
    std::sort(data.scores.begin(), data.scores.end(), 
              [](const ScoreEntry& a, const ScoreEntry& b) {
                  return a.score > b.score;
              });
}

void HighScore::updateDisplay() {
    for (int i = 0; i < data.MAX_SCORES; i++) {
        if (i < data.scores.size()) {
            std::ostringstream oss;
            oss << std::setw(2) << (i + 1) << ". "
                << std::setw(12) << std::left << data.scores[i].playerName
                << std::setw(8) << std::right << data.scores[i].score
                << "  Lv." << data.scores[i].level
                << "  " << data.scores[i].date;
            
            scoreTexts[i].setString(oss.str());
            scoreTexts[i].setFillColor(sf::Color::White);
        } else {
            scoreTexts[i].setString("");
        }
    }
}

void HighScore::parseScoreLine(const std::string& line, ScoreEntry& entry) const {
    std::istringstream iss(line);
    std::string token;
    
    // Format: PlayerName Score Level Date
    if (std::getline(iss, entry.playerName, ' ') &&
        iss >> entry.score &&
        iss >> entry.level &&
        std::getline(iss, entry.date)) {
        
        // Remove leading space from date
        if (!entry.date.empty() && entry.date[0] == ' ') {
            entry.date = entry.date.substr(1);
        }
    } else {
        entry = ScoreEntry(); // Reset to default if parsing fails
    }
}

std::string HighScore::formatScoreEntry(const ScoreEntry& entry) const {
    std::ostringstream oss;
    oss << entry.playerName << " " 
        << entry.score << " " 
        << entry.level << " " 
        << entry.date;
    return oss.str();
}
