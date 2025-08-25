#pragma once

#include "Common.hpp"
#include "AStar.hpp"

struct TankData {
    TankType type;
    sf::Vector2f position;
    sf::Vector2f velocity;
    Direction direction;
    int health;
    int maxHealth;
    float speed;
    bool alive;
    float shootCooldown;
    float shootTimer;
    int playerIndex;
    int score;
    int lives;
    PlayerControls controls;
};

struct AIData {
    sf::Vector2f targetPosition;
    float aiUpdateTimer;
    float directionChangeTimer;
    float stuckTimer;
    Direction lastDirection;
    sf::Vector2f lastPosition;
    bool isStuck;
    float aggressiveness;
    float accuracy;
    std::vector<Vector2i> currentPath;
    int pathIndex;
    int level;
    int pointValue;
};

class Tank {
public:
    Tank(TankType type, sf::Vector2f position);
    virtual ~Tank();
    
    virtual void update(float deltaTime);
    virtual void render(sf::RenderWindow& window);
    
    // Movement
    void move(Direction direction);
    void stop();
    void setPosition(sf::Vector2f position);
    sf::Vector2f getPosition() const;
    Direction getDirection() const;
    
    // Combat
    bool canShoot() const;
    void shoot();
    void takeDamage(int damage = 1);
    void heal(int amount = 1);
    
    // Status
    bool isAlive() const;
    bool isPlayer() const;
    TankType getType() const;
    int getHealth() const;
    int getMaxHealth() const;
    
    // Collision
    sf::FloatRect getBounds() const;
    bool checkCollision(const sf::FloatRect& other) const;
    
    // Properties
    void setSpeed(float speed);
    float getSpeed() const;
    void setShootCooldown(float cooldown);
    
    // AI specific (for enemies)
    virtual void setTarget(sf::Vector2f target) { (void)target; }
    virtual void setPathfinder(AStar* pathfinder) { (void)pathfinder; }
    virtual void setLevel(int level) { (void)level; }
    virtual int getPointValue() const { return 100; }

    // Player specific
    virtual int getPlayerIndex() const { return 0; }
    virtual int getScore() const { return 0; }
    virtual void addScore(int points) { (void)points; }
    virtual int getLives() const { return 0; }
    virtual void addLife() {}
    virtual void loseLife() {}
    virtual void setControls(const PlayerControls& controls) { (void)controls; }
    
protected:
    TankData tankData;
    sf::RectangleShape shape;
    sf::Color baseColor;
    
    // Methods
    void updateVisual();
    void updateMovement(float deltaTime);
    void updateShooting(float deltaTime);
    
    virtual void handleInput() {}
    virtual void updateAI(float deltaTime) { (void)deltaTime; }
};
