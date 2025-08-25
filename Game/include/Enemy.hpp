#pragma once

#include "Tank.hpp"
#include "Map.hpp"

class Enemy : public Tank {
public:
    Enemy(TankType type, sf::Vector2f position, int level = 1);
    ~Enemy() override;
    
    void update(float deltaTime) override;
    void render(sf::RenderWindow& window) override;
    
    // AI behavior overrides
    void setTarget(sf::Vector2f target) override;
    void setPathfinder(AStar* pathfinder) override;
    void setLevel(int level) override;
    int getPointValue() const override;
    
    // Map reference for pathfinding
    void setMap(Map* map);
    
protected:
    void updateAI(float deltaTime) override;
    
private:
    AIData aiData;
    Map* gameMap;
    AStar* pathfinder;
    
    // AI methods
    void updateMovementAI(float deltaTime);
    void updateShootingAI(float deltaTime);
    void updatePathfinding();
    void findNewDirection();
    bool canMoveInDirection(Direction dir);
    bool isPlayerInSight(sf::Vector2f playerPos);
    Direction getDirectionToTarget(sf::Vector2f target);
    void checkIfStuck(float deltaTime);
    void adjustDifficultyByLevel();
    
    // A* pathfinding
    bool findPathToTarget(sf::Vector2f target);
    Vector2i getNextPathStep();
    bool isValidMove(Vector2i from, Vector2i to);
    
    // Behavior patterns
    void behaviorAggressive(float deltaTime);
    void behaviorDefensive(float deltaTime);
    void behaviorPatrol(float deltaTime);
    void behaviorHunt(float deltaTime);
};
