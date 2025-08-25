#include "Player.hpp"

Player::Player(int index, sf::Vector2f position)
    : Tank(index == 0 ? TankType::PLAYER1 : TankType::PLAYER2, position)
    , wasShootPressed(false)
{
    tankData.playerIndex = index;
    setupDefaultControls();
}

Player::~Player() {
}

void Player::setupDefaultControls() {
    if (tankData.playerIndex == 0) {
        // Player 1: WASD + Space
        tankData.controls.up = sf::Keyboard::W;
        tankData.controls.down = sf::Keyboard::S;
        tankData.controls.left = sf::Keyboard::A;
        tankData.controls.right = sf::Keyboard::D;
        tankData.controls.shoot = sf::Keyboard::Space;
    } else {
        // Player 2: Arrow keys + Enter
        tankData.controls.up = sf::Keyboard::Up;
        tankData.controls.down = sf::Keyboard::Down;
        tankData.controls.left = sf::Keyboard::Left;
        tankData.controls.right = sf::Keyboard::Right;
        tankData.controls.shoot = sf::Keyboard::Return;
    }
}

void Player::update(float deltaTime) {
    Tank::update(deltaTime);
}

void Player::handleInput() {
    if (!tankData.alive) return;
    
    // Movement input
    bool moving = false;
    
    if (sf::Keyboard::isKeyPressed(tankData.controls.up)) {
        move(Direction::UP);
        moving = true;
    } else if (sf::Keyboard::isKeyPressed(tankData.controls.down)) {
        move(Direction::DOWN);
        moving = true;
    } else if (sf::Keyboard::isKeyPressed(tankData.controls.left)) {
        move(Direction::LEFT);
        moving = true;
    } else if (sf::Keyboard::isKeyPressed(tankData.controls.right)) {
        move(Direction::RIGHT);
        moving = true;
    }
    
    if (!moving) {
        stop();
    }
    
    // Shooting input (only shoot on key press, not hold)
    bool shootPressed = sf::Keyboard::isKeyPressed(tankData.controls.shoot);
    if (shootPressed && !wasShootPressed && canShoot()) {
        shoot();
    }
    wasShootPressed = shootPressed;
}

int Player::getPlayerIndex() const {
    return tankData.playerIndex;
}

int Player::getScore() const {
    return tankData.score;
}

void Player::addScore(int points) {
    tankData.score += points;
}

int Player::getLives() const {
    return tankData.lives;
}

void Player::addLife() {
    tankData.lives++;
}

void Player::loseLife() {
    if (tankData.lives > 0) {
        tankData.lives--;
    }
}

void Player::setControls(const PlayerControls& controls) {
    tankData.controls = controls;
}
