#pragma once

#include "Tank.hpp"

class Player : public Tank {
public:
    Player(int playerIndex, sf::Vector2f position);
    ~Player() override;
    
    void update(float deltaTime) override;
    
    // Player specific overrides
    int getPlayerIndex() const override;
    int getScore() const override;
    void addScore(int points) override;
    int getLives() const override;
    void addLife() override;
    void loseLife() override;
    void setControls(const PlayerControls& controls) override;
    
protected:
    void handleInput() override;
    
private:
    bool wasShootPressed;
    
    void setupDefaultControls();
};
