#include <SFML/Graphics.hpp>
#include <string>
#include <vector>
#include <cmath>
#include <memory>
#include <algorithm>
#include <limits>

#include "playerManager.h"
#include "objects.h"
#include "../helper/collision.h"

namespace {
// Finds the upper or lower polygon edge that overlaps the player's horizontal span.
bool getVerticalSurfaceY(const sf::ConvexShape& shape, float left, float right,
                         bool topSurface, float& surfaceY) {
    // These points include the shape's position, rotation, and other transforms.
    const std::vector<sf::Vector2f> points = getPointsOfHitbox(shape);
    if (points.size() < 3) return false;

    // The polygon center lets us determine which direction each edge faces.
    sf::Vector2f center{0.f, 0.f};
    for (const sf::Vector2f& point : points) {
        center += point;
    }
    center /= static_cast<float>(points.size());

    bool foundSurface = false;
    surfaceY = topSurface ? std::numeric_limits<float>::max()
                          : std::numeric_limits<float>::lowest();

    for (std::size_t i = 0; i < points.size(); ++i) {
        const sf::Vector2f a = points[i];
        const sf::Vector2f b = points[(i + 1) % points.size()];
        const sf::Vector2f edge = b - a;
        const float edgeLength = std::sqrt(edge.x * edge.x + edge.y * edge.y);
        // Vertical edges cannot provide a y value for a given x.
        if (edgeLength == 0.f || a.x == b.x) continue;

        // Keep only edges whose outward normal points up for a floor,
        // or down for a ceiling.
        sf::Vector2f outwardNormal{edge.y / edgeLength, -edge.x / edgeLength};
        const sf::Vector2f midpoint = (a + b) / 2.f;
        const sf::Vector2f toCenter = center - midpoint;
        if (outwardNormal.x * toCenter.x + outwardNormal.y * toCenter.y > 0.f) {
            outwardNormal = -outwardNormal;
        }

        if (topSurface ? outwardNormal.y >= 0.f : outwardNormal.y <= 0.f) continue;

        const float overlapLeft = std::max(left, std::min(a.x, b.x));
        const float overlapRight = std::min(right, std::max(a.x, b.x));
        if (overlapLeft > overlapRight) continue;

        // Interpolate the edge height at both ends of the player's overlap.
        const float slope = (b.y - a.y) / (b.x - a.x);
        const float yAtLeft = a.y + (overlapLeft - a.x) * slope;
        const float yAtRight = a.y + (overlapRight - a.x) * slope;
        const float candidateY = topSurface ? std::min(yAtLeft, yAtRight)
                                            : std::max(yAtLeft, yAtRight);
        // Select the closest top edge or lowest underside among matching edges.
        surfaceY = topSurface ? std::min(surfaceY, candidateY)
                              : std::max(surfaceY, candidateY);
        foundSurface = true;
    }

    return foundSurface;
}
}

PlayerManager::PlayerManager() {

    makeIntoBox(size,hitbox);
    hitbox.setPosition(pos - size / 2.f);
    makeIntoBox(sf::Vector2{size.x,5.f},feetBox);
    feetBox.setPosition(hitbox.getPosition() + sf::Vector2f(0.f, size.y-5.f));
}

void PlayerManager::setPlayerMode(const PlayerType& newType){
    switch (newType)
    {
    case PlayerType::cube:
        type=PlayerType::cube;
        currGravity=cubeGravity;
        maxVerticalSpeed=cubeMaxVerticalSpeed;
        break;
    case PlayerType::ship:
        type=PlayerType::ship;
        currGravity=shipGravity;
        maxVerticalSpeed=shipMaxVerticalSpeed;
        break;
    }
}

void PlayerManager::reset() {
    alive=true;
    grounded=false;
    canJumpFromOrb=false;

    pos=startPos;
    speedY = 0;
    
    setPlayerMode(PlayerType::cube);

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
    //check for interactions
    for(auto& o : objects){
        if(o->interactible==false) continue;

        if(checkCollision(o->hitbox,hitbox)){
            if(type!=PlayerType::cube && o->type==ObjectType::portalCube){
                setPlayerMode(PlayerType::cube);
            }
            else if(type!=PlayerType::ship && o->type==ObjectType::portalShip){
                setPlayerMode(PlayerType::ship);
            }
        }
    }

    // Kill the player on deadly objects or solid objects overlapping from the side.
    const float playerLeft = hitbox.getPosition().x;
    const float playerRight = playerLeft + size.x;
    const float playerTop = hitbox.getPosition().y;
    const float playerBottom = playerTop + size.y;
    constexpr float verticalContactTolerance = 2.f;

    for (const auto& o : objects) {
        if (!checkCollision(hitbox, o->hitbox)) continue;
        if (o->deadly) {
            alive = false;
            return;
        }
        if (!o->solid) continue;

        float surfaceY;
        const bool onTopSurface =
            getVerticalSurfaceY(o->hitbox, playerLeft, playerRight, true, surfaceY) &&
            std::abs(playerBottom - surfaceY) <= verticalContactTolerance;
        const bool underBottomSurface =
            getVerticalSurfaceY(o->hitbox, playerLeft, playerRight, false, surfaceY) &&
            std::abs(playerTop - surfaceY) <= verticalContactTolerance;

        if (!onTopSurface && !underBottomSurface) {
            alive = false;
            return;
        }
    }

    //calcute Y speed
    speedY+=currGravity*dt;

    //clamp y speed
    if(speedY<-maxVerticalSpeed.first) speedY=-maxVerticalSpeed.first;
    if(speedY>maxVerticalSpeed.second) speedY=maxVerticalSpeed.second;

    //check Y movement
    const float movement = speedY * dt;
    sf::ConvexShape tempHitbox = hitbox;
    tempHitbox.setPosition(hitbox.getPosition() + sf::Vector2f(0.f, movement));

    const float previousTop = hitbox.getPosition().y;
    const float previousBottom = previousTop + size.y;
    const float nextTop = tempHitbox.getPosition().y;
    const float nextBottom = nextTop + size.y;
    bool collided = false;
    float snapSurfaceY = speedY > 0.f ? std::numeric_limits<float>::max()
                                      : std::numeric_limits<float>::lowest();

    // Only resolve surfaces crossed during this frame, avoiding snaps from
    // merely overlapping a polygon's side.
    if (speedY != 0.f) {
        for (const auto& o : objects) {
            if (!o->solid) continue;

            float surfaceY;
            const bool topSurface = speedY > 0.f;
            if (!getVerticalSurfaceY(o->hitbox, playerLeft, playerRight,
                                     topSurface, surfaceY)) {
                continue;
            }

            const bool crossedSurface = topSurface
                ? previousBottom <= surfaceY && nextBottom >= surfaceY
                : previousTop >= surfaceY && nextTop <= surfaceY;
            if (!crossedSurface) continue;

            // If several surfaces were crossed, resolve the first one reached.
            if (!collided || (topSurface ? surfaceY < snapSurfaceY
                                         : surfaceY > snapSurfaceY)) {
                snapSurfaceY = surfaceY;
                collided = true;
            }
        }
    }

    if (collided) {
        // Align the player's bottom with a floor, or top with a ceiling.
        const float snappedY = speedY > 0.f ? snapSurfaceY - size.y : snapSurfaceY;
        tempHitbox.setPosition(tempHitbox.getPosition().x, snappedY);
        speedY = 0.f;
    }

    //set the calculated numbers
    hitbox = tempHitbox;
    pos = hitbox.getPosition() + size / 2.f;

    //check grounded state
    grounded=false;
    feetBox.setPosition(hitbox.getPosition() + sf::Vector2f(0.f, size.y-5.f));
    for(auto& o : objects){
        if(!o->solid) continue;
        if(!checkCollision(feetBox,o->hitbox)) continue;
        grounded = true;
        break;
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
    if(type!=PlayerType::cube) return;
    if(!grounded && !canJumpFromOrb && coyoteTimer<=0) return;
    speedY= -cubeJumpPower;
    jumpBufferTimer=0;
    coyoteTimer=0;
}

void PlayerManager::onHoldJump(const float dt){
    if(!isJumpHeldDown) return;
    if(type!=PlayerType::ship) return;

    speedY-=shipThrustPower*dt;
}
