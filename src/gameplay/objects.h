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
    spikeFloor,
    platform,
    portalCube,
    portalShip
};


//podstwowy obiekt, będzie miał podklasy dla każdego typu obiektu (np blok poniżej)
struct BaseObject{
    protected:
    sf::Vector2f pos{0,0};

    public:
    ObjectType type = ObjectType::none;

    bool deadly=false;
    bool solid=false;
    bool interactible=false;

    sf::Vector2f center{0,0};
    sf::ConvexShape hitbox;
    // Local-space rectangle defining the rendered texture's size and offset.
    sf::FloatRect textureBox{0.f, 0.f, 0.f, 0.f};
    float rotation=0;

    //handles setting both pos and hitbox position
    void setPosition(const sf::Vector2f& newPos);
    sf::Vector2f getPos(){ return pos; }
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

struct SpikeFloor : BaseObject{
    SpikeFloor(const sf::Vector2f& posT, float rotationT,const sf::Vector2f& tileSize);
};

struct Platform : BaseObject{
    Platform(const sf::Vector2f& posT, float rotationT,const sf::Vector2f& tileSize);
};

//portal zmieniający w kostkę
struct CubePortal : BaseObject{
    CubePortal(const sf::Vector2f& posT, float rotationT,const sf::Vector2f& tileSize);
};

//portal zmieniający w kostkę
struct ShipPortal : BaseObject{
    ShipPortal(const sf::Vector2f& posT, float rotationT,const sf::Vector2f& tileSize);
};