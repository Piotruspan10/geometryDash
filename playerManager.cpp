#include <SFML/Graphics.hpp>
#include <string>
#include <vector>
#include <cmath>
#include <memory>

#include "playerManager.h"
#include "objects.h"

PlayerManager::PlayerManager() {
    hitbox.setPointCount(4);
    hitbox.setPoint(0,{0,0});
    hitbox.setPoint(1,{size.x,0});
    hitbox.setPoint(2,{size.x,size.y});
    hitbox.setPoint(3,{0,size.y});
}

void PlayerManager::reset() {
    alive=true;
    grounded=false;
    canJumpFromOrb=false;

    pos={100,400};
    speedY = 0;
    currGravity = baseGravity;

    hitbox.setPointCount(4);
    hitbox.setPoint(0,{0,0});
    hitbox.setPoint(1,{size.x,0});
    hitbox.setPoint(2,{size.x,size.y});
    hitbox.setPoint(3,{0,size.y});
}

void PlayerManager::update(const float dt, std::vector<std::unique_ptr<BaseObject>> objects) {
    speedY+=currGravity*dt;
    pos.y+=speedY;

   hitbox.setPosition(pos-(size/2.f));
}

void PlayerManager::jump() {
    speedY= -jumpPower;
}

void PlayerManager::drawDebug(sf::RenderWindow& window) {
    sf::ConvexShape debugShape;
    debugShape=hitbox;
    debugShape.setFillColor(sf::Color(200,50,50,80));
    window.draw(debugShape);

    sf::CircleShape posPoint;
    posPoint.setRadius(2);
    posPoint.setOrigin(posPoint.getRadius(),posPoint.getRadius());
    posPoint.setFillColor(sf::Color(50,50,200));
    posPoint.setPosition(pos);
    window.draw(posPoint);
}