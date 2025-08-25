#pragma once

#include "Common.hpp"

struct BulletData {
    sf::Vector2f position;
    sf::Vector2f velocity;
    Direction direction;
    bool active;
    bool playerBullet;
    int damage;
    float speed;
    float lifetime;
    float maxLifetime;
    int ownerId;
    TankType ownerType;
};

class Bullet {
public:
    Bullet(sf::Vector2f position, Direction direction, bool isPlayerBullet, int damage = 1);
    ~Bullet();
    
    void update(float deltaTime);
    void render(sf::RenderWindow& window);
    
    // Properties
    sf::Vector2f getPosition() const;
    Direction getDirection() const;
    sf::FloatRect getBounds() const;
    bool isActive() const;
    bool isPlayerBullet() const;
    int getDamage() const;
    int getOwnerId() const;
    
    // State
    void deactivate();
    void setSpeed(float speed);
    void setOwner(int ownerId, TankType ownerType);
    
    // Collision
    bool checkCollision(const sf::FloatRect& other) const;
    bool checkCollision(const Bullet& other) const;
    
private:
    BulletData data;
    sf::CircleShape shape;
    sf::Color color;
    
    void updateMovement(float deltaTime);
    void updateLifetime(float deltaTime);
    void checkBounds();
    void setupVisual();
};
