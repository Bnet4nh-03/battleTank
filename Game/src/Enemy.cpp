#include "Enemy.hpp"
#include <functional>

Enemy::Enemy(TankType type, sf::Vector2f position, int level)
    : Tank(type, position)
    , gameMap(nullptr)
    , pathfinder(nullptr)
{
    aiData.level = level;
    aiData.targetPosition = position;
    aiData.aiUpdateTimer = 0.0f;
    aiData.directionChangeTimer = 0.0f;
    aiData.stuckTimer = 0.0f;
    aiData.lastDirection = Direction::UP;
    aiData.lastPosition = position;
    aiData.isStuck = false;
    aiData.aggressiveness = 0.5f;
    aiData.accuracy = 0.7f;
    aiData.pathIndex = 0;
    
    // Set point values based on type
    switch (type) {
        case TankType::ENEMY_BASIC:
            aiData.pointValue = 100;
            break;
        case TankType::ENEMY_FAST:
            aiData.pointValue = 200;
            break;
        case TankType::ENEMY_POWER:
            aiData.pointValue = 300;
            break;
        case TankType::ENEMY_ARMOR:
            aiData.pointValue = 400;
            break;
        default:
            aiData.pointValue = 100;
            break;
    }
    
    adjustDifficultyByLevel();
}

Enemy::~Enemy() {
}

void Enemy::update(float deltaTime) {
    Tank::update(deltaTime);
}

void Enemy::render(sf::RenderWindow& window) {
    Tank::render(window);
    
    // Draw level indicator for higher level enemies
    if (aiData.level > 1) {
        sf::CircleShape levelIndicator(3.f);
        levelIndicator.setFillColor(sf::Color::White);
        for (int i = 0; i < std::min(aiData.level - 1, 3); i++) {
            levelIndicator.setPosition(tankData.position.x - 8.f + static_cast<float>(i * 4), 
                                     tankData.position.y + 15.f);
            window.draw(levelIndicator);
        }
    }
}

void Enemy::setTarget(sf::Vector2f target) {
    aiData.targetPosition = target;
}

void Enemy::setPathfinder(AStar* pf) {
    pathfinder = pf;
}

void Enemy::setLevel(int level) {
    aiData.level = level;
    adjustDifficultyByLevel();
}

int Enemy::getPointValue() const {
    return aiData.pointValue * aiData.level;
}

void Enemy::setMap(Map* map) {
    gameMap = map;
}

void Enemy::updateAI(float deltaTime) {
    if (!tankData.alive || !gameMap) return;
    
    aiData.aiUpdateTimer += deltaTime;
    aiData.directionChangeTimer += deltaTime;
    
    checkIfStuck(deltaTime);
    updateMovementAI(deltaTime);
    updateShootingAI(deltaTime);
}

void Enemy::updateMovementAI(float deltaTime) {
    // Update AI every 0.05 seconds for more responsive behavior
    if (aiData.aiUpdateTimer < 0.05f) return;
    aiData.aiUpdateTimer = 0.0f;

    // Always try to use pathfinding first if available
    if (pathfinder && gameMap) {
        // Try pathfinding to target every 0.5 seconds
        static float pathfindingTimer = 0.0f;
        pathfindingTimer += deltaTime;

        if (pathfindingTimer > 0.5f || aiData.currentPath.empty()) {
            if (findPathToTarget(aiData.targetPosition)) {
                pathfindingTimer = 0.0f;
            }
        }

        // Follow path if available
        if (!aiData.currentPath.empty() && aiData.pathIndex < static_cast<int>(aiData.currentPath.size())) {
            Vector2i nextStep = getNextPathStep();
            if (nextStep.x != -1) {
                sf::Vector2f nextPos = gridToWorld(nextStep);
                Direction targetDir = getDirectionToTarget(nextPos);

                if (canMoveInDirection(targetDir)) {
                    move(targetDir);
                    return; // Successfully following path
                }
            }
        }
    }

    // Fallback to behavior patterns if pathfinding fails
    switch (tankData.type) {
        case TankType::ENEMY_BASIC:
            behaviorPatrol(deltaTime);
            break;
        case TankType::ENEMY_FAST:
            behaviorHunt(deltaTime);
            break;
        case TankType::ENEMY_POWER:
            behaviorAggressive(deltaTime);
            break;
        case TankType::ENEMY_ARMOR:
            behaviorDefensive(deltaTime);
            break;
        default:
            behaviorPatrol(deltaTime);
            break;
    }
}

void Enemy::updateShootingAI(float deltaTime) {
    (void)deltaTime; // Suppress unused parameter warning

    if (!canShoot()) return;

    // Check if player is in line of sight and in shooting direction
    if (isPlayerInSight(aiData.targetPosition)) {
        // Check if we're facing the right direction to hit the player
        Direction dirToPlayer = getDirectionToTarget(aiData.targetPosition);

        if (dirToPlayer == tankData.direction) {
            // We're facing the player, high chance to shoot
            float shootChance = aiData.accuracy * (1.0f + static_cast<float>(aiData.level) * 0.3f);
            if ((rand() % 100) < (shootChance * 100.f)) {
                shoot();
                return;
            }
        } else {
            // Turn to face player first, then maybe shoot
            tankData.direction = dirToPlayer;
            float turnAndShootChance = aiData.accuracy * 0.5f;
            if ((rand() % 100) < (turnAndShootChance * 100.f)) {
                shoot();
                return;
            }
        }
    }

    // Aggressive shooting when close to target
    float distanceToTarget = distance(tankData.position, aiData.targetPosition);
    if (distanceToTarget < TILE_SIZE * 4.f) {
        float closeRangeShootChance = aiData.aggressiveness * 0.3f;
        if ((rand() % 100) < (closeRangeShootChance * 100.f)) {
            shoot();
        }
    }
}

void Enemy::behaviorAggressive(float deltaTime) {
    (void)deltaTime; // Suppress unused parameter warning

    // Move directly towards target
    Direction targetDir = getDirectionToTarget(aiData.targetPosition);

    if (canMoveInDirection(targetDir)) {
        move(targetDir);
    } else {
        // Find alternative direction
        findNewDirection();
    }
}

void Enemy::behaviorDefensive(float deltaTime) {
    // Move towards target but avoid direct confrontation
    float distanceToTarget = distance(tankData.position, aiData.targetPosition);
    
    if (distanceToTarget < TILE_SIZE * 3.f) {
        // Too close, move away
        Direction awayDir = getDirectionToTarget(aiData.targetPosition);
        // Reverse direction
        int dirInt = (static_cast<int>(awayDir) + 2) % 4;
        Direction oppositeDir = static_cast<Direction>(dirInt);
        
        if (canMoveInDirection(oppositeDir)) {
            move(oppositeDir);
        } else {
            findNewDirection();
        }
    } else {
        // Move towards target
        behaviorAggressive(deltaTime);
    }
}

void Enemy::behaviorPatrol(float deltaTime) {
    (void)deltaTime; // Suppress unused parameter warning

    // Simple patrol behavior - change direction periodically
    if (aiData.directionChangeTimer > 2.0f || aiData.isStuck) {
        findNewDirection();
        aiData.directionChangeTimer = 0.0f;
    } else {
        if (canMoveInDirection(tankData.direction)) {
            move(tankData.direction);
        } else {
            findNewDirection();
        }
    }
}

void Enemy::behaviorHunt(float deltaTime) {
    (void)deltaTime; // Suppress unused parameter warning

    // Smart hunting - prioritize direct path to target
    float distanceToTarget = distance(tankData.position, aiData.targetPosition);

    // If close to target, move directly
    if (distanceToTarget < TILE_SIZE * 3.f) {
        Direction targetDir = getDirectionToTarget(aiData.targetPosition);
        if (canMoveInDirection(targetDir)) {
            move(targetDir);
            return;
        }
    }

    // Try to move towards target using smart pathfinding
    Direction targetDir = getDirectionToTarget(aiData.targetPosition);

    // Try primary direction
    if (canMoveInDirection(targetDir)) {
        move(targetDir);
    } else {
        // Try alternative directions that get us closer
        std::vector<Direction> alternatives;
        sf::Vector2f dirToTarget = aiData.targetPosition - tankData.position;

        if (std::abs(dirToTarget.x) > std::abs(dirToTarget.y)) {
            // Horizontal movement preferred
            alternatives.push_back(dirToTarget.x > 0 ? Direction::RIGHT : Direction::LEFT);
            alternatives.push_back(dirToTarget.y > 0 ? Direction::DOWN : Direction::UP);
        } else {
            // Vertical movement preferred
            alternatives.push_back(dirToTarget.y > 0 ? Direction::DOWN : Direction::UP);
            alternatives.push_back(dirToTarget.x > 0 ? Direction::RIGHT : Direction::LEFT);
        }

        // Try alternatives
        bool moved = false;
        for (Direction dir : alternatives) {
            if (canMoveInDirection(dir)) {
                move(dir);
                moved = true;
                break;
            }
        }

        if (!moved) {
            findNewDirection();
        }
    }
}

void Enemy::findNewDirection() {
    std::vector<Direction> possibleDirections;
    
    for (int i = 0; i < 4; i++) {
        Direction dir = static_cast<Direction>(i);
        if (canMoveInDirection(dir)) {
            possibleDirections.push_back(dir);
        }
    }
    
    if (!possibleDirections.empty()) {
        tankData.direction = possibleDirections[rand() % possibleDirections.size()];
        aiData.lastDirection = tankData.direction;
        aiData.isStuck = false;
        aiData.stuckTimer = 0.0f;
    }
}

bool Enemy::canMoveInDirection(Direction dir) {
    if (!gameMap) return true;
    
    sf::Vector2f testPos = tankData.position + directionToVector(dir) * static_cast<float>(TILE_SIZE);
    Vector2i gridPos = worldToGrid(testPos);
    
    return gameMap->isPassable(gridPos);
}

bool Enemy::isPlayerInSight(sf::Vector2f playerPos) {
    if (!gameMap) return false;

    sf::Vector2f dirToPlayer = playerPos - tankData.position;
    float dist = std::sqrt(dirToPlayer.x * dirToPlayer.x + dirToPlayer.y * dirToPlayer.y);

    if (dist > TILE_SIZE * 10.f) return false; // Max sight range

    // Check if there's a clear line of sight (no walls blocking)
    Vector2i currentGrid = worldToGrid(tankData.position);
    Vector2i targetGrid = worldToGrid(playerPos);

    // Simple line of sight check - check key points along the line
    int steps = static_cast<int>(dist / (TILE_SIZE / 2.f));
    steps = std::max(steps, 1);

    for (int i = 1; i < steps; i++) {
        float t = static_cast<float>(i) / static_cast<float>(steps);
        sf::Vector2f checkPos = tankData.position + dirToPlayer * t;
        Vector2i checkGrid = worldToGrid(checkPos);

        if (!gameMap->isPassable(checkGrid)) {
            return false; // Wall blocking line of sight
        }
    }

    // Check if player is in a reasonable direction
    sf::Vector2f faceDir = directionToVector(tankData.direction);
    float dot = (dirToPlayer.x * faceDir.x + dirToPlayer.y * faceDir.y) / dist;

    return dot > 0.3f; // Wider cone for better AI
}

Direction Enemy::getDirectionToTarget(sf::Vector2f target) {
    sf::Vector2f dirVector = target - tankData.position;
    
    if (std::abs(dirVector.x) > std::abs(dirVector.y)) {
        return (dirVector.x > 0.f) ? Direction::RIGHT : Direction::LEFT;
    } else {
        return (dirVector.y > 0.f) ? Direction::DOWN : Direction::UP;
    }
}

void Enemy::checkIfStuck(float deltaTime) {
    float distanceMoved = distance(tankData.position, aiData.lastPosition);
    
    if (distanceMoved < 5.0f) {
        aiData.stuckTimer += deltaTime;
        if (aiData.stuckTimer > 1.0f) {
            aiData.isStuck = true;
        }
    } else {
        aiData.stuckTimer = 0.0f;
        aiData.isStuck = false;
        aiData.lastPosition = tankData.position;
    }
}

void Enemy::adjustDifficultyByLevel() {
    // Increase AI capabilities based on level
    aiData.aggressiveness = std::min(0.5f + static_cast<float>(aiData.level) * 0.1f, 1.0f);
    aiData.accuracy = std::min(0.7f + static_cast<float>(aiData.level) * 0.05f, 0.95f);
    
    // Adjust speed and shooting based on level
    tankData.speed *= (1.0f + static_cast<float>(aiData.level) * 0.1f);
    tankData.shootCooldown *= std::max(1.0f - static_cast<float>(aiData.level) * 0.1f, 0.3f);
}

bool Enemy::findPathToTarget(sf::Vector2f target) {
    if (!pathfinder || !gameMap) return false;

    Vector2i currentGrid = worldToGrid(tankData.position);
    Vector2i targetGrid = worldToGrid(target);

    // Create walkable function for A*
    std::function<bool(Vector2i)> isWalkable = [this](Vector2i pos) -> bool {
        return gameMap->isPassable(pos);
    };

    PathfindingResult result = pathfinder->findPath(currentGrid, targetGrid, isWalkable);

    if (result.pathFound) {
        aiData.currentPath = result.path;
        aiData.pathIndex = 0;
        return true;
    }

    return false;
}

Vector2i Enemy::getNextPathStep() {
    if (aiData.currentPath.empty() || aiData.pathIndex >= static_cast<int>(aiData.currentPath.size())) {
        return Vector2i(-1, -1);
    }

    return aiData.currentPath[aiData.pathIndex++];
}

bool Enemy::isValidMove(Vector2i from, Vector2i to) {
    (void)from; // Suppress unused parameter warning
    if (!gameMap) return false;
    return gameMap->isPassable(to);
}
