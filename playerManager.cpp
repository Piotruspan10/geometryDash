#include <SFML/Graphics.hpp>
#include <string>
#include <vector>
#include <cmath>
#include <memory>

#include "playerManager.h"
#include "objects.h"
#include "collision.h"

PlayerManager::PlayerManager() {

    makeIntoBox(size,hitbox);
    hitbox.setPosition(pos - size / 2.f);
    makeIntoBox(sf::Vector2{size.x,15.f},feetBox);
    feetBox.setPosition(hitbox.getPosition() + sf::Vector2f(0.f, size.x-5.f));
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
    hitbox.setPosition(pos - size / 2.f);

    jumpBufferTimer=0;
    coyoteTimer=0;
}

void PlayerManager::update(const float dt, const std::vector<std::unique_ptr<BaseObject>>& objects) {
    //calcute Y speed
    speedY+=currGravity*dt;

    //check Y movement
    const float movement = speedY * dt;
    sf::ConvexShape tempHitbox = hitbox;
    tempHitbox.setPosition(hitbox.getPosition() + sf::Vector2f(0.f, movement));

    for(auto& o : objects){
        if(!o->solid) continue;

        if(!checkCollision(tempHitbox,o->hitbox)) continue;

        if (speedY >= 0.f) {
            tempHitbox.setPosition(
                tempHitbox.getPosition().x,
                o->hitbox.getPosition().y - size.y
            );
        }

        speedY = 0.f;
    }


    //set the calculated numbers
    hitbox = tempHitbox;
    pos = hitbox.getPosition() + size / 2.f;

    //check grounded state
    grounded=false;
    feetBox.setPosition(hitbox.getPosition() + sf::Vector2f(0.f, size.x-5.f));
    for(auto& o : objects){
        if(!o->solid) continue;
        if(!checkCollision(feetBox,o->hitbox)) continue;
        grounded = true;
    }

    //set coyote timer
    if(grounded){
        coyoteTimer=coyoteTime;
    }
    else if(coyoteTimer>0){
        coyoteTimer-=dt;
    }

    if(jumpBufferTimer>0){
        internalJump();
        jumpBufferTimer-=dt;
    }
}

void PlayerManager::jump() {
    jumpBufferTimer=jumpBufferTime;

    internalJump();
}

void PlayerManager::internalJump() {
    if(!grounded && !canJumpFromOrb && coyoteTimer<=0) return;
    speedY= -jumpPower;
    jumpBufferTimer=0;
}

void PlayerManager::drawDebug(sf::RenderWindow& window) {
    sf::ConvexShape debugShape;
    debugShape=hitbox;
    debugShape.setFillColor(sf::Color(200,50,50,80));
    window.draw(debugShape);

    debugShape=feetBox;
    debugShape.setFillColor(sf::Color(50,200,50,80));
    window.draw(debugShape);

    sf::CircleShape posPoint;
    posPoint.setRadius(2);
    posPoint.setOrigin(posPoint.getRadius(),posPoint.getRadius());
    posPoint.setFillColor(sf::Color(50,50,200));
    posPoint.setPosition(pos);
    window.draw(posPoint);
}