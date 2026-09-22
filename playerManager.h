//////////////////////////////////////////
//  Player
//  -updatowanie gracza, kontrolki, tryby gracza
//
//  -posiadsa klase gracza i jego typy
//////////////////////////////////////////

#include <SFML/Graphics.hpp>
#include <string>
#include <vector>
#include <cmath>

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
    const sf::Vector2f size{50.f,50.f};

    float speedY = 0;
    const float baseGravity = 60.f;
    float currGravity = baseGravity;
    float jumpPower = 16.f;
    bool grounded=true;
    bool canJumpFromOrb = false;

    PlayerManager();

    //resets all player values
    void reset();

    void update(const float dt);

    void jump();

    //draws debug hitbox and position
    void drawDebug(sf::RenderWindow& window);
};
