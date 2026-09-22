#include <SFML/Graphics.hpp>
#include <string>
#include <vector>
#include <cmath>
#include <fstream>

#pragma once

//typ objektu
enum class ObjectType{
    none,
    block,
    spike,
    portalCube,
    portalShip
};


//podstwowy obiekt, będzie miał podklasy dla każdego typu obiektu (np blok poniżej)
struct BaseObject{
    ObjectType type = ObjectType::none;
    bool deadly=false;
    bool solid=false;
    sf::Vector2f pos{0,0};
    sf::ConvexShape hitbox;
    float rotation=0;
};

//podstawowa ściana
struct Block : BaseObject{
    ObjectType type = ObjectType::block;

    Block(const sf::Vector2f& posT, float rotationT,const sf::Vector2f& tileSize);
};

//kolec
struct Spike : BaseObject{
    ObjectType type = ObjectType::spike;

    Spike(const sf::Vector2f& posT, float rotationT,const sf::Vector2f& tileSize);
};