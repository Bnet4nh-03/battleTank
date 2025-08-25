#include "Game.hpp"
#include "Player.hpp"
#include "Enemy.hpp"

Game::Game() {
    // Initialize game data
    gameData.currentState = GameState::MENU;
    gameData.previousState = GameState::MENU;
    gameData.currentLevel = 1;
    gameData.playerCount = 1;
    gameData.enemiesRemaining = 20;
    gameData.enemiesKilled = 0;
    gameData.enemySpawnTimer = 0.0f;
    gameData.gameTimer = 0.0f;
    gameData.maxEnemiesOnScreen = 4;
    gameData.enemySpawnRate = 3.0f;
    gameData.isRunning = false;
    gameData.deltaTime = 0.0f;
    
    gameData.playerScores.resize(2, 0);
    gameData.playerLives.resize(2, 3);
}

Game::~Game() {
    cleanup();
}

bool Game::initialize() {
    // Create window
    window.create(sf::VideoMode(config.windowWidth, config.windowHeight), 
                  "Battle City", sf::Style::Titlebar | sf::Style::Close);
    window.setFramerateLimit(60);
    window.setKeyRepeatEnabled(false);
    
    // Load font
    if (!font.loadFromFile("assets/fonts/arial.ttf")) {
        // Try alternative paths
        if (!font.loadFromFile("C:/Windows/Fonts/arial.ttf")) {
            std::cout << "Warning: Could not load font. Using default font." << std::endl;
        }
    }
    
    // Initialize components
    menu = std::make_unique<Menu>();
    if (!menu->initialize(font)) {
        std::cerr << "Failed to initialize menu!" << std::endl;
        return false;
    }
    
    gameMap = std::make_unique<Map>();
    if (!gameMap->initialize()) {
        std::cerr << "Failed to initialize map!" << std::endl;
        return false;
    }
    
    highScore = std::make_unique<HighScore>();
    if (!highScore->initialize(font)) {
        std::cerr << "Failed to initialize high score system!" << std::endl;
        return false;
    }
    
    mapEditor = std::make_unique<MapEditor>();
    if (!mapEditor->initialize(font, gameMap.get())) {
        std::cerr << "Failed to initialize map editor!" << std::endl;
        return false;
    }
    
    pathfinder = std::make_unique<AStar>(MAP_WIDTH, MAP_HEIGHT);
    
    // Load high scores
    highScore->loadFromFile();
    
    gameData.isRunning = true;
    return true;
}

void Game::run() {
    while (gameData.isRunning && window.isOpen()) {
        gameData.deltaTime = clock.restart().asSeconds();
        
        handleEvents();
        update();
        render();
    }
}

void Game::cleanup() {
    players.clear();
    enemies.clear();
    bullets.clear();
}

void Game::handleEvents() {
    sf::Event event;
    while (window.pollEvent(event)) {
        if (event.type == sf::Event::Closed) {
            gameData.isRunning = false;
            return;
        }
        
        switch (gameData.currentState) {
            case GameState::MENU:
                handleMenuEvents(event);
                break;
            case GameState::PLAYING_1P:
            case GameState::PLAYING_2P:
            case GameState::PAUSE:
                handleGameEvents(event);
                break;
            case GameState::MAP_EDITOR:
                handleMapEditorEvents(event);
                break;
            case GameState::HIGH_SCORES:
                if (event.type == sf::Event::KeyPressed) {
                    if (event.key.code == sf::Keyboard::Escape ||
                        event.key.code == sf::Keyboard::Enter) {
                        changeState(GameState::MENU);
                    } else {
                        highScore->handleInput(event.key.code);
                    }
                }
                break;
            case GameState::GAME_OVER:
                if (event.type == sf::Event::KeyPressed) {
                    if (event.key.code == sf::Keyboard::Escape ||
                        event.key.code == sf::Keyboard::Enter) {
                        changeState(GameState::MENU);
                    } else if (event.key.code == sf::Keyboard::R) {
                        resetLevel();
                        changeState((gameData.playerCount == 1) ? GameState::PLAYING_1P : GameState::PLAYING_2P);
                    }
                }
                break;
        }
    }
}

void Game::handleMenuEvents(const sf::Event& event) {
    if (event.type == sf::Event::KeyPressed) {
        if (event.key.code == sf::Keyboard::Escape) {
            gameData.isRunning = false;
            return;
        }
        
        menu->handleInput(event.key.code);
        
        if (event.key.code == sf::Keyboard::Enter || event.key.code == sf::Keyboard::Space) {
            auto selected = menu->getSelectedOption();
            
            switch (selected) {
                case Menu::Option::SINGLE_PLAYER:
                    startGame(1);
                    break;
                case Menu::Option::TWO_PLAYERS:
                    startGame(2);
                    break;
                case Menu::Option::MAP_EDITOR:
                    changeState(GameState::MAP_EDITOR);
                    break;
                case Menu::Option::HIGH_SCORES:
                    changeState(GameState::HIGH_SCORES);
                    break;
                case Menu::Option::EXIT:
                    gameData.isRunning = false;
                    break;
                case Menu::Option::COUNT:
                    // Do nothing for COUNT
                    break;
            }
        }
    }
}

void Game::handleGameEvents(const sf::Event& event) {
    if (event.type == sf::Event::KeyPressed) {
        if (event.key.code == sf::Keyboard::Escape) {
            if (gameData.currentState == GameState::PAUSE) {
                resumeGame();
            } else {
                pauseGame();
            }
        }
    }
}

void Game::handleMapEditorEvents(const sf::Event& event) {
    if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::Escape) {
        changeState(GameState::MENU);
    } else {
        mapEditor->handleEvent(event);
    }
}

void Game::update() {
    switch (gameData.currentState) {
        case GameState::MENU:
            updateMenu();
            break;
        case GameState::PLAYING_1P:
        case GameState::PLAYING_2P:
            updateGame();
            break;
        case GameState::MAP_EDITOR:
            updateMapEditor();
            break;
        case GameState::HIGH_SCORES:
            highScore->update(gameData.deltaTime);
            break;
        case GameState::PAUSE:
            // Don't update game logic when paused
            break;
        case GameState::GAME_OVER:
            // Game over state
            break;
    }
}

void Game::updateMenu() {
    menu->update(gameData.deltaTime);
}

void Game::updateGame() {
    gameData.gameTimer += gameData.deltaTime;
    
    updateTanks();
    updateBullets();
    updateCollisions();
    updateEnemySpawning();
    removeDeadEntities();
    
    // Check win/lose conditions
    if (gameData.currentState == GameState::PLAYING_1P) {
        // Single player mode - complete level when all enemies defeated
        if (isLevelComplete()) {
            nextLevel();
        }

        // Check if player is dead
        bool anyPlayerAlive = false;
        for (auto& player : players) {
            if (player && player->isAlive() && player->getLives() > 0) {
                anyPlayerAlive = true;
                break;
            }
        }

        if (!anyPlayerAlive) {
            gameOver();
        }
    } else if (gameData.currentState == GameState::PLAYING_2P) {
        // Two player PvP mode - check if only one player remains
        int alivePlayers = 0;
        int lastAlivePlayer = -1;

        for (int i = 0; i < static_cast<int>(players.size()); i++) {
            if (players[static_cast<size_t>(i)] && players[static_cast<size_t>(i)]->isAlive() &&
                players[static_cast<size_t>(i)]->getLives() > 0) {
                alivePlayers++;
                lastAlivePlayer = i;
            }
        }

        if (alivePlayers <= 1) {
            // Game over - show winner
            gameOver();
        }
    }
    
    // Check if base is destroyed
    if (gameMap->isBaseDestroyed()) {
        gameOver();
    }
}

void Game::updateMapEditor() {
    mapEditor->update(gameData.deltaTime);
}

void Game::updateTanks() {
    // Update players
    for (auto& player : players) {
        if (player && player->isAlive()) {
            bool wasAbleToShoot = player->canShoot();
            player->update(gameData.deltaTime);

            // Check if player shot
            if (wasAbleToShoot && !player->canShoot()) {
                sf::Vector2f bulletPos = player->getPosition();
                sf::Vector2f dirVector = directionToVector(player->getDirection());
                bulletPos += dirVector * (TILE_SIZE / 2.f + 5.f);
                createBulletWithOwner(bulletPos, player->getDirection(), true, player->getPlayerIndex(), 1);
            }
        }
    }

    // Update enemies
    for (auto& enemy : enemies) {
        if (enemy && enemy->isAlive()) {
            // Set target to nearest alive player
            sf::Vector2f nearestPlayerPos;
            float nearestDistance = std::numeric_limits<float>::max();
            bool foundTarget = false;

            for (auto& player : players) {
                if (player && player->isAlive()) {
                    float dist = distance(enemy->getPosition(), player->getPosition());
                    if (dist < nearestDistance) {
                        nearestDistance = dist;
                        nearestPlayerPos = player->getPosition();
                        foundTarget = true;
                    }
                }
            }

            if (foundTarget) {
                enemy->setTarget(nearestPlayerPos);
            }

            bool wasAbleToShoot = enemy->canShoot();
            enemy->update(gameData.deltaTime);

            // Check if enemy shot
            if (wasAbleToShoot && !enemy->canShoot()) {
                sf::Vector2f bulletPos = enemy->getPosition();
                sf::Vector2f dirVector = directionToVector(enemy->getDirection());
                bulletPos += dirVector * (TILE_SIZE / 2.f + 5.f);
                createBulletWithOwner(bulletPos, enemy->getDirection(), false, -1, 1);
            }
        }
    }
}

void Game::updateBullets() {
    for (auto& bullet : bullets) {
        if (bullet && bullet->isActive()) {
            bullet->update(gameData.deltaTime);
        }
    }
}

void Game::updateCollisions() {
    checkBulletWallCollisions();
    checkBulletCollisions();
    checkBulletBulletCollisions();
    checkTankWallCollisions();
}

void Game::updateEnemySpawning() {
    // Only spawn enemies in single player mode
    if (gameData.currentState != GameState::PLAYING_1P) return;

    if (static_cast<int>(enemies.size()) < gameData.maxEnemiesOnScreen && gameData.enemiesRemaining > 0) {
        gameData.enemySpawnTimer += gameData.deltaTime;
        if (gameData.enemySpawnTimer >= gameData.enemySpawnRate) {
            spawnEnemy();
            gameData.enemySpawnTimer = 0.0f;
        }
    }
}

void Game::render() {
    window.clear(Colors::BACKGROUND);

    switch (gameData.currentState) {
        case GameState::MENU:
            renderMenu();
            break;
        case GameState::PLAYING_1P:
        case GameState::PLAYING_2P:
            renderGame();
            break;
        case GameState::MAP_EDITOR:
            renderMapEditor();
            break;
        case GameState::HIGH_SCORES:
            renderHighScores();
            break;
        case GameState::GAME_OVER:
            renderGame();
            renderGameOver();
            break;
        case GameState::PAUSE:
            renderGame();
            // Render pause overlay
            {
                sf::RectangleShape overlay(sf::Vector2f(static_cast<float>(config.windowWidth),
                                                        static_cast<float>(config.windowHeight)));
                overlay.setFillColor(sf::Color(0, 0, 0, 128));
                window.draw(overlay);

                sf::Text pauseText;
                pauseText.setFont(font);
                pauseText.setString("PAUSED\nPress ESC to resume");
                pauseText.setCharacterSize(36);
                pauseText.setFillColor(sf::Color::White);

                sf::FloatRect bounds = pauseText.getLocalBounds();
                pauseText.setPosition(
                    (config.windowWidth - bounds.width) / 2.f,
                    (config.windowHeight - bounds.height) / 2.f
                );
                window.draw(pauseText);
            }
            break;
    }

    window.display();
}

void Game::renderMenu() {
    if (menu) {
        menu->render(window);
    }
}

void Game::renderGame() {
    // Render map
    if (gameMap) {
        gameMap->render(window);
    }

    // Render players
    for (auto& player : players) {
        if (player && player->isAlive()) {
            player->render(window);
        }
    }

    // Render enemies
    for (auto& enemy : enemies) {
        if (enemy && enemy->isAlive()) {
            enemy->render(window);
        }
    }

    // Render bullets
    for (auto& bullet : bullets) {
        if (bullet && bullet->isActive()) {
            bullet->render(window);
        }
    }

    // Render UI
    renderUI();
}

void Game::renderMapEditor() {
    if (mapEditor) {
        mapEditor->render(window);
    }
}

void Game::renderUI() {
    // Player 1 info
    sf::Text p1Info;
    p1Info.setFont(font);
    p1Info.setCharacterSize(16);
    p1Info.setFillColor(sf::Color::White);
    p1Info.setPosition(10.f, 10.f);

    std::string p1Text = "P1 Score: " + std::to_string(gameData.playerScores[0]) +
                        "\nP1 Lives: " + std::to_string(gameData.playerLives[0]);
    p1Info.setString(p1Text);
    window.draw(p1Info);

    // Player 2 info (if applicable)
    if (gameData.playerCount == 2) {
        sf::Text p2Info;
        p2Info.setFont(font);
        p2Info.setCharacterSize(16);
        p2Info.setFillColor(sf::Color::White);
        p2Info.setPosition(10.f, 60.f);

        std::string p2Text = "P2 Score: " + std::to_string(gameData.playerScores[1]) +
                            "\nP2 Lives: " + std::to_string(gameData.playerLives[1]);
        p2Info.setString(p2Text);
        window.draw(p2Info);
    }

    // Level and enemies info
    sf::Text levelInfo;
    levelInfo.setFont(font);
    levelInfo.setCharacterSize(16);
    levelInfo.setFillColor(sf::Color::White);
    levelInfo.setPosition(static_cast<float>(config.windowWidth - 150), 10.f);

    std::string levelText = "Level: " + std::to_string(gameData.currentLevel) +
                           "\nEnemies: " + std::to_string(gameData.enemiesRemaining);
    levelInfo.setString(levelText);
    window.draw(levelInfo);
}

void Game::renderGameOver() {
    sf::RectangleShape overlay(sf::Vector2f(static_cast<float>(config.windowWidth),
                                           static_cast<float>(config.windowHeight)));
    overlay.setFillColor(sf::Color(0, 0, 0, 200));
    window.draw(overlay);

    sf::Text gameOverText;
    gameOverText.setFont(font);
    gameOverText.setCharacterSize(48);
    gameOverText.setFillColor(sf::Color::Red);

    // Different messages for different game modes
    if (gameData.currentState == GameState::PLAYING_2P) {
        // PvP mode - show winner
        int winner = -1;
        for (int i = 0; i < static_cast<int>(players.size()); i++) {
            if (players[static_cast<size_t>(i)] && players[static_cast<size_t>(i)]->isAlive() &&
                players[static_cast<size_t>(i)]->getLives() > 0) {
                winner = i + 1;
                break;
            }
        }

        if (winner != -1) {
            gameOverText.setString("PLAYER " + std::to_string(winner) + " WINS!");
            gameOverText.setFillColor(sf::Color::Green);
        } else {
            gameOverText.setString("DRAW!");
            gameOverText.setFillColor(sf::Color::Yellow);
        }
    } else {
        gameOverText.setString("GAME OVER");
    }

    sf::FloatRect bounds = gameOverText.getLocalBounds();
    gameOverText.setPosition(
        (config.windowWidth - bounds.width) / 2.f,
        config.windowHeight / 2.f - 100.f
    );
    window.draw(gameOverText);

    sf::Text instructionText;
    instructionText.setFont(font);
    instructionText.setCharacterSize(24);
    instructionText.setFillColor(sf::Color::White);

    if (gameData.currentState == GameState::PLAYING_2P) {
        instructionText.setString("Press R for rematch or ESC for menu");
    } else {
        instructionText.setString("Press R to restart or ESC for menu");
    }

    bounds = instructionText.getLocalBounds();
    instructionText.setPosition(
        (config.windowWidth - bounds.width) / 2.f,
        config.windowHeight / 2.f + 50.f
    );
    window.draw(instructionText);

    // Show final scores
    sf::Text scoreText;
    scoreText.setFont(font);
    scoreText.setCharacterSize(20);
    scoreText.setFillColor(sf::Color::Yellow);

    if (gameData.currentState == GameState::PLAYING_2P) {
        std::string scoreString = "Player 1 Score: " + std::to_string(gameData.playerScores[0]);
        if (gameData.playerCount == 2) {
            scoreString += "\nPlayer 2 Score: " + std::to_string(gameData.playerScores[1]);
        }
        scoreText.setString(scoreString);
    } else {
        std::string scoreString = "Final Score: " + std::to_string(gameData.playerScores[0]);
        scoreText.setString(scoreString);
    }

    bounds = scoreText.getLocalBounds();
    scoreText.setPosition(
        (config.windowWidth - bounds.width) / 2.f,
        config.windowHeight / 2.f
    );
    window.draw(scoreText);
}

void Game::renderHighScores() {
    if (highScore) {
        highScore->render(window);
    }
}

void Game::startGame(int numPlayers) {
    gameData.playerCount = numPlayers;
    gameData.currentLevel = 1;

    // Reset player data
    for (int i = 0; i < 2; i++) {
        gameData.playerScores[i] = 0;
        gameData.playerLives[i] = 3;
    }

    resetLevel();
    changeState((numPlayers == 1) ? GameState::PLAYING_1P : GameState::PLAYING_2P);
}

void Game::resetLevel() {
    // Clear existing entities
    players.clear();
    enemies.clear();
    bullets.clear();

    // Reset counters based on game mode
    if (gameData.currentState == GameState::PLAYING_1P) {
        gameData.enemiesRemaining = 20;
        gameData.enemiesKilled = 0;
        gameData.enemySpawnTimer = 0.0f;
        updateDifficulty();
    } else {
        // PvP mode - no enemies
        gameData.enemiesRemaining = 0;
        gameData.enemiesKilled = 0;
        gameData.enemySpawnTimer = 0.0f;
    }

    gameData.gameTimer = 0.0f;

    // Load/generate map
    if (gameData.currentState == GameState::PLAYING_1P) {
        gameMap->loadLevel(gameData.currentLevel);
    } else {
        // PvP mode - use simpler map
        gameMap->loadLevel(1); // Use level 1 map for PvP
    }

    // Create players
    for (int i = 0; i < gameData.playerCount; i++) {
        spawnPlayer(i);
    }
}

void Game::nextLevel() {
    gameData.currentLevel++;

    // Bonus points for completing level
    for (int i = 0; i < gameData.playerCount; i++) {
        gameData.playerScores[i] += 1000 * gameData.currentLevel;
        if (players[i]) {
            players[i]->addScore(1000 * gameData.currentLevel);
        }
    }

    resetLevel();
}

void Game::gameOver() {
    changeState(GameState::GAME_OVER);

    // Check for high scores
    for (int i = 0; i < gameData.playerCount; i++) {
        if (highScore->isHighScore(gameData.playerScores[i])) {
            std::string playerName = "PLAYER" + std::to_string(i + 1);
            highScore->addScore(playerName, gameData.playerScores[i], gameData.currentLevel);
        }
    }

    highScore->saveToFile();
}

void Game::pauseGame() {
    if (gameData.currentState == GameState::PLAYING_1P || gameData.currentState == GameState::PLAYING_2P) {
        gameData.previousState = gameData.currentState;
        gameData.currentState = GameState::PAUSE;
    }
}

void Game::resumeGame() {
    if (gameData.currentState == GameState::PAUSE) {
        gameData.currentState = gameData.previousState;
    }
}

void Game::spawnEnemy() {
    if (gameData.enemiesRemaining <= 0) return;

    // Choose enemy type based on level
    TankType enemyType = TankType::ENEMY_BASIC;
    int typeRoll = rand() % 100;

    if (gameData.currentLevel >= 5 && typeRoll < 20) {
        enemyType = TankType::ENEMY_ARMOR;
    } else if (gameData.currentLevel >= 3 && typeRoll < 40) {
        enemyType = TankType::ENEMY_POWER;
    } else if (gameData.currentLevel >= 2 && typeRoll < 60) {
        enemyType = TankType::ENEMY_FAST;
    }

    sf::Vector2f spawnPos = getEnemySpawnPosition();
    auto enemy = std::make_unique<Enemy>(enemyType, spawnPos, gameData.currentLevel);
    enemy->setMap(gameMap.get());
    enemy->setPathfinder(pathfinder.get());

    // Set target to nearest player
    if (!players.empty() && players[0]) {
        enemy->setTarget(players[0]->getPosition());
    }

    enemies.push_back(std::move(enemy));
    gameData.enemiesRemaining--;
}

void Game::spawnPlayer(int playerIndex) {
    if (playerIndex >= gameData.playerCount) return;

    sf::Vector2f spawnPos = getPlayerSpawnPosition(playerIndex);
    auto player = std::make_unique<Player>(playerIndex, spawnPos);

    // Ensure we have enough space in players vector
    if (static_cast<int>(players.size()) <= playerIndex) {
        players.resize(static_cast<size_t>(playerIndex + 1));
    }

    players[static_cast<size_t>(playerIndex)] = std::move(player);
}

void Game::createBullet(sf::Vector2f position, Direction direction, bool isPlayerBullet, int damage) {
    auto bullet = std::make_unique<Bullet>(position, direction, isPlayerBullet, damage);
    bullets.push_back(std::move(bullet));
}

void Game::createBulletWithOwner(sf::Vector2f position, Direction direction, bool isPlayerBullet, int ownerId, int damage) {
    auto bullet = std::make_unique<Bullet>(position, direction, isPlayerBullet, damage);
    bullet->setOwner(ownerId, isPlayerBullet ? TankType::PLAYER1 : TankType::ENEMY_BASIC);
    bullets.push_back(std::move(bullet));
}

void Game::removeDeadEntities() {
    // Remove dead enemies
    enemies.erase(
        std::remove_if(enemies.begin(), enemies.end(),
            [this](const std::unique_ptr<Tank>& enemy) {
                if (!enemy->isAlive()) {
                    gameData.enemiesKilled++;
                    return true;
                }
                return false;
            }),
        enemies.end()
    );

    // Remove inactive bullets
    bullets.erase(
        std::remove_if(bullets.begin(), bullets.end(),
            [](const std::unique_ptr<Bullet>& bullet) {
                return !bullet->isActive();
            }),
        bullets.end()
    );
}

void Game::checkBulletCollisions() {
    for (auto& bullet : bullets) {
        if (!bullet || !bullet->isActive()) continue;

        sf::FloatRect bulletBounds = bullet->getBounds();
        int bulletOwner = bullet->getOwnerId();

        // Check bullet vs tanks
        if (bullet->isPlayerBullet()) {
            // Player bullet - check what it can hit based on game mode
            if (gameData.currentState == GameState::PLAYING_2P) {
                // 2P Mode: Players can hit each other AND enemies

                // Check vs other players
                for (auto& player : players) {
                    if (player && player->isAlive() && player->getPlayerIndex() != bulletOwner &&
                        player->checkCollision(bulletBounds)) {
                        player->takeDamage(bullet->getDamage());
                        bullet->deactivate();

                        if (!player->isAlive()) {
                            player->loseLife();
                            int playerIdx = player->getPlayerIndex();
                            if (playerIdx >= 0 && playerIdx < static_cast<int>(gameData.playerLives.size())) {
                                gameData.playerLives[static_cast<size_t>(playerIdx)] = player->getLives();
                            }

                            // Add score to shooter
                            if (bulletOwner >= 0 && bulletOwner < static_cast<int>(players.size()) &&
                                players[static_cast<size_t>(bulletOwner)]) {
                                players[static_cast<size_t>(bulletOwner)]->addScore(500); // PvP kill bonus
                                gameData.playerScores[static_cast<size_t>(bulletOwner)] = players[static_cast<size_t>(bulletOwner)]->getScore();
                            }

                            if (player->getLives() > 0) {
                                // Respawn player
                                player->setPosition(getPlayerSpawnPosition(player->getPlayerIndex()));
                                player->heal(player->getMaxHealth());
                            }
                        }
                        break;
                    }
                }

                // Check vs enemies
                for (auto& enemy : enemies) {
                    if (enemy && enemy->isAlive() && enemy->checkCollision(bulletBounds)) {
                        enemy->takeDamage(bullet->getDamage());
                        bullet->deactivate();

                        if (!enemy->isAlive()) {
                            // Add score to shooter
                            if (bulletOwner >= 0 && bulletOwner < static_cast<int>(players.size()) &&
                                players[static_cast<size_t>(bulletOwner)]) {
                                players[static_cast<size_t>(bulletOwner)]->addScore(enemy->getPointValue());
                                gameData.playerScores[static_cast<size_t>(bulletOwner)] = players[static_cast<size_t>(bulletOwner)]->getScore();
                            }
                        }
                        break;
                    }
                }
            } else {
                // 1P Mode: Player bullets only hit enemies
                for (auto& enemy : enemies) {
                    if (enemy && enemy->isAlive() && enemy->checkCollision(bulletBounds)) {
                        enemy->takeDamage(bullet->getDamage());
                        bullet->deactivate();

                        if (!enemy->isAlive()) {
                            // Add score to shooter
                            if (bulletOwner >= 0 && bulletOwner < static_cast<int>(players.size()) &&
                                players[static_cast<size_t>(bulletOwner)]) {
                                players[static_cast<size_t>(bulletOwner)]->addScore(enemy->getPointValue());
                                gameData.playerScores[static_cast<size_t>(bulletOwner)] = players[static_cast<size_t>(bulletOwner)]->getScore();
                            }
                        }
                        break;
                    }
                }
            }
        } else {
            // Enemy bullet vs players
            for (auto& player : players) {
                if (player && player->isAlive() && player->checkCollision(bulletBounds)) {
                    player->takeDamage(bullet->getDamage());
                    bullet->deactivate();

                    if (!player->isAlive()) {
                        player->loseLife();
                        int playerIdx = player->getPlayerIndex();
                        if (playerIdx >= 0 && playerIdx < static_cast<int>(gameData.playerLives.size())) {
                            gameData.playerLives[static_cast<size_t>(playerIdx)] = player->getLives();
                        }

                        if (player->getLives() > 0) {
                            // Respawn player
                            player->setPosition(getPlayerSpawnPosition(player->getPlayerIndex()));
                            player->heal(player->getMaxHealth());
                        }
                    }
                    break;
                }
            }
        }
    }
}

void Game::checkBulletWallCollisions() {
    for (auto& bullet : bullets) {
        if (!bullet || !bullet->isActive()) continue;

        sf::FloatRect bulletBounds = bullet->getBounds();

        if (gameMap->checkCollision(bulletBounds)) {
            Vector2i gridPos = worldToGrid(bullet->getPosition());

            if (gameMap->isDestructible(gridPos)) {
                gameMap->destroyTile(gridPos);
            }

            bullet->deactivate();
        }
    }
}

void Game::checkBulletBulletCollisions() {
    for (size_t i = 0; i < bullets.size(); i++) {
        if (!bullets[i] || !bullets[i]->isActive()) continue;

        for (size_t j = i + 1; j < bullets.size(); j++) {
            if (!bullets[j] || !bullets[j]->isActive()) continue;

            // Check if bullets are from different sides (player vs enemy)
            if (bullets[i]->isPlayerBullet() != bullets[j]->isPlayerBullet()) {
                if (bullets[i]->checkCollision(*bullets[j])) {
                    bullets[i]->deactivate();
                    bullets[j]->deactivate();
                    break;
                }
            }
        }
    }
}

void Game::checkTankWallCollisions() {
    // Check player wall collisions
    for (auto& player : players) {
        if (!player || !player->isAlive()) continue;

        sf::FloatRect bounds = player->getBounds();
        if (gameMap->checkCollision(bounds)) {
            // Move player back to previous position
            sf::Vector2f pos = player->getPosition();
            sf::Vector2f dir = directionToVector(player->getDirection());
            player->setPosition(pos - dir * config.tankSpeed * gameData.deltaTime);
        }
    }

    // Check enemy wall collisions
    for (auto& enemy : enemies) {
        if (!enemy || !enemy->isAlive()) continue;

        sf::FloatRect bounds = enemy->getBounds();
        if (gameMap->checkCollision(bounds)) {
            // Move enemy back to previous position
            sf::Vector2f pos = enemy->getPosition();
            sf::Vector2f dir = directionToVector(enemy->getDirection());
            enemy->setPosition(pos - dir * config.tankSpeed * gameData.deltaTime);
        }
    }
}

sf::Vector2f Game::getPlayerSpawnPosition(int playerIndex) {
    sf::Vector2f spawnPositions[] = {
        sf::Vector2f(static_cast<float>(TILE_SIZE * 2), static_cast<float>(TILE_SIZE * (MAP_HEIGHT - 2))),
        sf::Vector2f(static_cast<float>(TILE_SIZE * 4), static_cast<float>(TILE_SIZE * (MAP_HEIGHT - 2)))
    };

    return spawnPositions[playerIndex % 2];
}

sf::Vector2f Game::getEnemySpawnPosition() {
    sf::Vector2f spawnPositions[] = {
        sf::Vector2f(static_cast<float>(TILE_SIZE * 2), static_cast<float>(TILE_SIZE * 2)),
        sf::Vector2f(static_cast<float>(TILE_SIZE * (MAP_WIDTH / 2)), static_cast<float>(TILE_SIZE * 2)),
        sf::Vector2f(static_cast<float>(TILE_SIZE * (MAP_WIDTH - 3)), static_cast<float>(TILE_SIZE * 2))
    };

    return spawnPositions[rand() % 3];
}

void Game::updateDifficulty() {
    // Increase difficulty based on level
    gameData.maxEnemiesOnScreen = std::min(4 + (gameData.currentLevel - 1) / 2, 8);
    gameData.enemySpawnRate = std::max(3.0f - static_cast<float>(gameData.currentLevel - 1) * 0.2f, 1.0f);
}

bool Game::isLevelComplete() {
    return gameData.enemiesRemaining <= 0 && enemies.empty();
}

void Game::changeState(GameState newState) {
    gameData.previousState = gameData.currentState;
    gameData.currentState = newState;

    // State-specific setup
    switch (newState) {
        case GameState::MENU:
            menu->setVisible(true);
            break;
        case GameState::HIGH_SCORES:
            highScore->setVisible(true);
            break;
        default:
            if (menu) menu->setVisible(false);
            if (highScore) highScore->setVisible(false);
            break;
    }
}

bool Game::isKeyPressed(sf::Keyboard::Key key) {
    return sf::Keyboard::isKeyPressed(key);
}
