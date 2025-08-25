#include "Tank.hpp"

Tank::Tank(TankType type, sf::Vector2f position) {
    tankData.type = type;
    tankData.position = position;
    tankData.velocity = sf::Vector2f(0.f, 0.f);
    tankData.direction = Direction::UP;
    tankData.health = 1;
    tankData.maxHealth = 1;
    tankData.speed = TANK_SPEED;
    tankData.alive = true;
    tankData.shootCooldown = 0.5f;
    tankData.shootTimer = 0.0f;
    tankData.playerIndex = 0;
    tankData.score = 0;
    tankData.lives = 3;
    
    // Setup visual representation
    shape.setSize(sf::Vector2f(TILE_SIZE - 2.f, TILE_SIZE - 2.f));
    shape.setOrigin((TILE_SIZE - 2.f) / 2.f, (TILE_SIZE - 2.f) / 2.f);
    shape.setPosition(position);
    
    // Set color and properties based on tank type
    switch (type) {
        case TankType::PLAYER1:
            baseColor = Colors::PLAYER1;
            tankData.health = tankData.maxHealth = 3;
            tankData.shootCooldown = 0.3f;
            break;
        case TankType::PLAYER2:
            baseColor = Colors::PLAYER2;
            tankData.health = tankData.maxHealth = 3;
            tankData.shootCooldown = 0.3f;
            break;
        case TankType::ENEMY_BASIC:
            baseColor = Colors::ENEMY;
            tankData.health = tankData.maxHealth = 1;
            tankData.speed = TANK_SPEED * 0.8f;
            tankData.shootCooldown = 1.0f;
            break;
        case TankType::ENEMY_FAST:
            baseColor = sf::Color::Magenta;
            tankData.health = tankData.maxHealth = 1;
            tankData.speed = TANK_SPEED * 1.2f;
            tankData.shootCooldown = 0.8f;
            break;
        case TankType::ENEMY_POWER:
            baseColor = sf::Color::Yellow;
            tankData.health = tankData.maxHealth = 1;
            tankData.speed = TANK_SPEED * 0.9f;
            tankData.shootCooldown = 0.6f;
            break;
        case TankType::ENEMY_ARMOR:
            baseColor = sf::Color::Cyan;
            tankData.health = tankData.maxHealth = 3;
            tankData.speed = TANK_SPEED * 0.7f;
            tankData.shootCooldown = 1.2f;
            break;
    }
    
    updateVisual();
}

Tank::~Tank() {
}

void Tank::update(float deltaTime) {
    if (!tankData.alive) return;
    
    handleInput();
    updateAI(deltaTime);
    updateMovement(deltaTime);
    updateShooting(deltaTime);
    updateVisual();
}

void Tank::render(sf::RenderWindow& window) {
    if (!tankData.alive) return;
    
    window.draw(shape);
    
    // Draw health indicator for armored tanks
    if (tankData.type == TankType::ENEMY_ARMOR && tankData.health > 1) {
        for (int i = 0; i < tankData.health - 1; i++) {
            sf::CircleShape healthDot(2.f);
            healthDot.setFillColor(sf::Color::White);
            healthDot.setPosition(tankData.position.x - 10.f + static_cast<float>(i * 5), 
                                 tankData.position.y - 20.f);
            window.draw(healthDot);
        }
    }
}

void Tank::move(Direction dir) {
    if (!tankData.alive) return;
    
    tankData.direction = dir;
    sf::Vector2f dirVector = directionToVector(dir);
    tankData.velocity = dirVector * tankData.speed;
}

void Tank::stop() {
    tankData.velocity = sf::Vector2f(0.f, 0.f);
}

void Tank::setPosition(sf::Vector2f pos) {
    tankData.position = pos;
    shape.setPosition(pos);
}

sf::Vector2f Tank::getPosition() const {
    return tankData.position;
}

Direction Tank::getDirection() const {
    return tankData.direction;
}

bool Tank::canShoot() const {
    return tankData.alive && tankData.shootTimer <= 0.0f;
}

void Tank::shoot() {
    if (!canShoot()) return;

    tankData.shootTimer = tankData.shootCooldown;

    // Calculate bullet spawn position
    sf::Vector2f bulletPos = tankData.position;
    sf::Vector2f dirVector = directionToVector(tankData.direction);
    bulletPos += dirVector * (TILE_SIZE / 2.f + 5.f);

    // Note: Actual bullet creation should be handled by the game class
    // This method just resets the shoot timer and calculates position
}

void Tank::takeDamage(int damage) {
    if (!tankData.alive) return;
    
    tankData.health -= damage;
    if (tankData.health <= 0) {
        tankData.health = 0;
        tankData.alive = false;
    }
}

void Tank::heal(int amount) {
    if (!tankData.alive) return;
    
    tankData.health = std::min(tankData.health + amount, tankData.maxHealth);
    if (tankData.health > 0) {
        tankData.alive = true;
    }
}

bool Tank::isAlive() const {
    return tankData.alive;
}

bool Tank::isPlayer() const {
    return tankData.type == TankType::PLAYER1 || tankData.type == TankType::PLAYER2;
}

TankType Tank::getType() const {
    return tankData.type;
}

int Tank::getHealth() const {
    return tankData.health;
}

int Tank::getMaxHealth() const {
    return tankData.maxHealth;
}

sf::FloatRect Tank::getBounds() const {
    return shape.getGlobalBounds();
}

bool Tank::checkCollision(const sf::FloatRect& other) const {
    return getBounds().intersects(other);
}

void Tank::setSpeed(float speed) {
    tankData.speed = speed;
}

float Tank::getSpeed() const {
    return tankData.speed;
}

void Tank::setShootCooldown(float cooldown) {
    tankData.shootCooldown = cooldown;
}

void Tank::updateVisual() {
    shape.setFillColor(baseColor);
    shape.setPosition(tankData.position);
    
    // Rotate shape based on direction
    float rotation = 0.0f;
    switch (tankData.direction) {
        case Direction::UP:    rotation = 0.0f; break;
        case Direction::RIGHT: rotation = 90.0f; break;
        case Direction::DOWN:  rotation = 180.0f; break;
        case Direction::LEFT:  rotation = 270.0f; break;
    }
    shape.setRotation(rotation);
}

void Tank::updateMovement(float deltaTime) {
    if (!tankData.alive) return;
    
    tankData.position += tankData.velocity * deltaTime;
    
    // Keep tank within bounds
    tankData.position.x = std::max(TILE_SIZE / 2.f, 
                                  std::min(tankData.position.x, WINDOW_WIDTH - TILE_SIZE / 2.f));
    tankData.position.y = std::max(TILE_SIZE / 2.f, 
                                  std::min(tankData.position.y, WINDOW_HEIGHT - TILE_SIZE / 2.f));
}

void Tank::updateShooting(float deltaTime) {
    if (tankData.shootTimer > 0.0f) {
        tankData.shootTimer -= deltaTime;
    }
}
