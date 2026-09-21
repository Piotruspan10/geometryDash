#include <SFML/Graphics.hpp>
#include <string>
#include <vector>
#include <cmath>

#include "playerManager.h"

PlayerManager::PlayerManager() {
    hitbox.width=size.x;
    hitbox.height=size.y;
    hitbox.left=pos.x-(size.x/2.f);
    hitbox.top=pos.y-(size.y/2.f);
}

void PlayerManager::reset() {
    alive=true;
    grounded=false;
    canJumpFromOrb=false;

    pos={100,400};
    speedY = 0;
    currGravity = baseGravity;

    hitbox.width=size.x;
    hitbox.height=size.y;
    hitbox.left=pos.x-(size.x/2.f);
    hitbox.top=pos.y-(size.y/2.f);
}

void PlayerManager::update(const float dt) {
    speedY+=currGravity*dt;

    pos.y+=speedY;

    hitbox.left=pos.x-(size.x/2.f);
    hitbox.top=pos.y-(size.y/2.f);
}

void PlayerManager::jump() {
    speedY= -jumpPower;
}

void PlayerManager::drawDebug(sf::RenderWindow& window) {
    sf::RectangleShape debugShape;
    debugShape.setSize({hitbox.width,hitbox.height});
    debugShape.setPosition({hitbox.left,hitbox.top});
    debugShape.setFillColor(sf::Color(200,50,50,80));
    window.draw(debugShape);

    sf::CircleShape posPoint;
    posPoint.setRadius(2);
    posPoint.setOrigin(posPoint.getRadius(),posPoint.getRadius());
    posPoint.setFillColor(sf::Color(50,50,200));
    posPoint.setPosition(pos);
    window.draw(posPoint);
}