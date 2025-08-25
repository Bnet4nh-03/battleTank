#include "Bullet.hpp"

Bullet::Bullet(sf::Vector2f position, Direction direction, bool isPlayer, int damage) {
    data.position = position;
    data.direction = direction;
    data.active = true;
    data.playerBullet = isPlayer;
    data.damage = damage;
    data.speed = BULLET_SPEED;
    data.lifetime = 0.0f;
    data.maxLifetime = 3.0f;
    data.ownerId = -1;
    data.ownerType = TankType::ENEMY_BASIC;
    
    data.velocity = directionToVector(direction) * data.speed;
    setupVisual();
}

Bullet::~Bullet() {
}

void Bullet::setupVisual() {
    shape.setRadius(3.f);
    shape.setOrigin(3.f, 3.f);
    shape.setPosition(data.position);
    
    if (data.playerBullet) {
        color = Colors::BULLET;
    } else {
        color = sf::Color::Red;
    }
    
    shape.setFillColor(color);
}

void Bullet::update(float deltaTime) {
    if (!data.active) return;
    
    updateMovement(deltaTime);
    updateLifetime(deltaTime);
    checkBounds();
}

void Bullet::updateMovement(float deltaTime) {
    data.position += data.velocity * deltaTime;
    shape.setPosition(data.position);
}

void Bullet::updateLifetime(float deltaTime) {
    data.lifetime += deltaTime;
    if (data.lifetime >= data.maxLifetime) {
        data.active = false;
    }
}

void Bullet::checkBounds() {
    if (data.position.x < 0.f || data.position.x > static_cast<float>(WINDOW_WIDTH) ||
        data.position.y < 0.f || data.position.y > static_cast<float>(WINDOW_HEIGHT)) {
        data.active = false;
    }
}

void Bullet::render(sf::RenderWindow& window) {
    if (data.active) {
        window.draw(shape);
    }
}

sf::Vector2f Bullet::getPosition() const {
    return data.position;
}

Direction Bullet::getDirection() const {
    return data.direction;
}

sf::FloatRect Bullet::getBounds() const {
    return shape.getGlobalBounds();
}

bool Bullet::isActive() const {
    return data.active;
}

bool Bullet::isPlayerBullet() const {
    return data.playerBullet;
}

int Bullet::getDamage() const {
    return data.damage;
}

int Bullet::getOwnerId() const {
    return data.ownerId;
}

void Bullet::deactivate() {
    data.active = false;
}

void Bullet::setSpeed(float speed) {
    data.speed = speed;
    data.velocity = directionToVector(data.direction) * speed;
}

void Bullet::setOwner(int ownerId, TankType ownerType) {
    data.ownerId = ownerId;
    data.ownerType = ownerType;
}

bool Bullet::checkCollision(const sf::FloatRect& other) const {
    return getBounds().intersects(other);
}

bool Bullet::checkCollision(const Bullet& other) const {
    return getBounds().intersects(other.getBounds());
}
