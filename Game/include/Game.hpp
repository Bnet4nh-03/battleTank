#pragma once

#include "Common.hpp"
#include "Menu.hpp"
#include "Map.hpp"
#include "Tank.hpp"
#include "Bullet.hpp"
#include "HighScore.hpp"
#include "MapEditor.hpp"
#include "AStar.hpp"

struct GameData {
    GameState currentState;
    GameState previousState;

    int currentLevel;
    int playerCount;

    int enemiesRemaining;
    int enemiesKilled;
    float enemySpawnTimer;
    float gameTimer;
    int maxEnemiesOnScreen;
    float enemySpawnRate;

    std::vector<int> playerScores;
    std::vector<int> playerLives;

    bool isRunning;
    float deltaTime;
};

class Game {
    public:
        Game();
        ~Game();
        
        bool initialize();
        void run();
        void cleanup();
        
    private:
        // Core systems
        sf::RenderWindow window;
        sf::Clock clock;
        sf::Font font;
        GameConfig config;
        GameData gameData;
        
        // Game components
        std::unique_ptr<Menu> menu;
        std::unique_ptr<Map> gameMap;
        std::unique_ptr<HighScore> highScore;
        std::unique_ptr<MapEditor> mapEditor;
        std::unique_ptr<AStar> pathfinder;
        
        // Game objects
        std::vector<std::unique_ptr<Tank>> players;
        std::vector<std::unique_ptr<Tank>> enemies;
        std::vector<std::unique_ptr<Bullet>> bullets;
        
        // Event handling
        void handleEvents();
        void handleMenuEvents(const sf::Event& event);
        void handleGameEvents(const sf::Event& event);
        void handleMapEditorEvents(const sf::Event& event);
        
        // Update functions
        void update();
        void updateMenu();
        void updateGame();
        void updateMapEditor();
        void updateTanks();
        void updateBullets();
        void updateCollisions();
        void updateEnemySpawning();
        
        // Render functions
        void render();
        void renderMenu();
        void renderGame();
        void renderMapEditor();
        void renderUI();
        void renderGameOver();
        void renderHighScores();
        
        // Game logic
        void startGame(int playerCount);
        void resetLevel();
        void nextLevel();
        void gameOver();
        void pauseGame();
        void resumeGame();
        
        // Entity management
        void spawnEnemy();
        void spawnPlayer(int playerIndex);
        void createBullet(sf::Vector2f position, Direction direction, bool isPlayerBullet, int damage = 1);
        void createBulletWithOwner(sf::Vector2f position, Direction direction, bool isPlayerBullet, int ownerId, int damage = 1);
        void removeDeadEntities();
        
        // Collision detection
        void checkBulletCollisions();
        void checkTankCollisions();
        void checkBulletWallCollisions();
        void checkTankWallCollisions();
        void checkBulletBulletCollisions();
        
        // Utility
        sf::Vector2f getPlayerSpawnPosition(int playerIndex);
        sf::Vector2f getEnemySpawnPosition();
        void updateDifficulty();
        bool isLevelComplete();
        void saveHighScore(int score);
        
        // State management
        void changeState(GameState newState);
        
        // Input handling
        bool isKeyPressed(sf::Keyboard::Key key);
};
