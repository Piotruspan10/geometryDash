//////////////////////////////////////////
//  Player
//  -updatowanie gracza, kontrolki, tryby gracza
//
//  -posiadsa klase gracza i jego typy
//////////////////////////////////////////

#include <SFML/Graphics.hpp>
#include <string>
#include <vector>
#include <memory>
#include <cmath>

#include "objects.h"

#pragma once

enum class PlayerType{
    cube,
    ship
};

//ogarnia gracza
class PlayerManager{
    public:
    bool alive=true;
    PlayerType type = PlayerType::cube;

    sf::Vector2f pos={100,400};
    sf::ConvexShape hitbox;
    sf::ConvexShape feetBox;
    const sf::Vector2f size{50.f,50.f};

    float speedY = 0;
    const float baseGravity = 3600.f;
    float currGravity = baseGravity;
    float jumpPower = 960.f;
    bool grounded=true;
    bool canJumpFromOrb = false;

    const float coyoteTime=0.10f;
    float coyoteTimer=0.f;
    const float jumpBufferTime = 0.10f;
    float jumpBufferTimer = 0.f;

    PlayerManager();

    //resets all player values
    void reset();

    void update(const float dt, const std::vector<std::unique_ptr<BaseObject>>& objects);

    void jump();

    //this one doesnt trigger the jump buffer
    void internalJump();

    //draws debug hitbox and position
    void drawDebug(sf::RenderWindow& window);
};
