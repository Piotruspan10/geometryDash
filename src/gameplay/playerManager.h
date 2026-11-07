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
    ship,
    size
};

//ogarnia gracza
class PlayerManager{
    public:
    //base stats
    bool alive=true;
    PlayerType type = PlayerType::cube;

    sf::Vector2f startPos{128,542};
    sf::Vector2f pos = startPos;
    sf::ConvexShape hitbox;
    sf::ConvexShape feetBox;
    const sf::Vector2f size{64.f,64.f};

    //cube stats
    const float cubeGravity = 4200.f;
    const float cubeJumpPower = 1100.f;
    const std::pair<float,float> cubeMaxVerticalSpeed = {3000,3000};

    //ship stats
    const float shipGravity = 1800.f;
    const float shipThrustPower = 3500.f;
    const std::pair<float,float> shipMaxVerticalSpeed = {500,500};

    //general jump stats
    float speedY = 0;
    float currGravity = cubeGravity;
    bool grounded=true;
    bool canJumpFromOrb = false;
    bool isJumpHeldDown = false;

    //first one is up speed, second one is down speed
    std::pair<float,float> maxVerticalSpeed = cubeMaxVerticalSpeed;

    //jump helper stats
    const float coyoteTime=0.10f;
    float coyoteTimer=0.f;
    const float jumpBufferTime = 0.08f;
    float jumpBufferTimer = 0.f;

    PlayerManager();

    void setPlayerMode(const PlayerType& newType);

    //resets all player values
    void reset();

    void update(const float dt, const std::vector<std::unique_ptr<BaseObject>>& objects);

    void jump();

    void onHoldJump(const float dt);

    //this one doesnt trigger the jump buffer
    void internalJump();
};
