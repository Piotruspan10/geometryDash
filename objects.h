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
    shortSpike,
    portalCube,
    portalShip
};


//podstwowy obiekt, będzie miał podklasy dla każdego typu obiektu (np blok poniżej)
struct BaseObject{
    ObjectType type = ObjectType::none;
    bool deadly=false;
    bool solid=false;
    bool interactible=false;
    sf::Vector2f pos{0,0};
    sf::ConvexShape hitbox;
    float rotation=0;
};

//podstawowa ściana
struct Block : BaseObject{
    Block(const sf::Vector2f& posT, float rotationT,const sf::Vector2f& tileSize);
};

//kolec
struct Spike : BaseObject{
    Spike(const sf::Vector2f& posT, float rotationT,const sf::Vector2f& tileSize);
};

//krótki kolec
struct ShortSpike : BaseObject{
    ShortSpike(const sf::Vector2f& posT, float rotationT,const sf::Vector2f& tileSize);
};

//portal zmieniający w kostkę
struct CubePortal : BaseObject{
    CubePortal(const sf::Vector2f& posT, float rotationT,const sf::Vector2f& tileSize);
};

//portal zmieniający w kostkę
struct ShipPortal : BaseObject{
    ShipPortal(const sf::Vector2f& posT, float rotationT,const sf::Vector2f& tileSize);
};