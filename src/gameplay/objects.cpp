#include <SFML/Graphics.hpp>
#include <string>
#include <vector>
#include <cmath>
#include <fstream>

#include "objects.h"
#include "../helper/collision.h"

void BaseObject::setPosition(const sf::Vector2f& newPos){
    pos=newPos;
    hitbox.setPosition(pos+center);
}

Block::Block(const sf::Vector2f& posT, float rotationT,const sf::Vector2f& tileSize){
    rotation=rotationT;
    type=ObjectType::block;

    //create hitbox
    makeIntoBox(tileSize,hitbox);
    hitbox.setRotation(rotation);

    //set up center
    center=sf::Vector2f{tileSize.x/2.f,tileSize.y/2.f};
    hitbox.setOrigin(center);

    textureBox={0.f,0.f,tileSize.x,tileSize.y};

    setPosition(posT);

    //properties
    solid=true;
}

Spike::Spike(const sf::Vector2f& posT, float rotationT,const sf::Vector2f& tileSize){
    rotation=rotationT;
    type=ObjectType::spike;

    //create hitbox
    hitbox.setPointCount(3);
    hitbox.setPoint(0,{tileSize.x/2.f,tileSize.y/4.f});
    hitbox.setPoint(1,{(tileSize.x*3.f)/4.f,(tileSize.y*3.f)/4.f});
    hitbox.setPoint(2,{tileSize.x/4.f,(tileSize.y*3.f)/4.f});
    hitbox.setRotation(rotation);

    //set up center
    center=sf::Vector2f{tileSize.x/2.f,tileSize.y/2.f};
    hitbox.setOrigin(center);

    textureBox={0.f,0.f,tileSize.x,tileSize.y};

    setPosition(posT);

    //properties
    deadly=true;
}

ShortSpike::ShortSpike(const sf::Vector2f& posT, float rotationT,const sf::Vector2f& tileSize){
    rotation=rotationT;
    type=ObjectType::shortSpike;

    //create hitbox
    hitbox.setPointCount(3);
    hitbox.setPoint(0,{tileSize.x/2.f,tileSize.y/2.f});
    hitbox.setPoint(1,{(tileSize.x*3.f)/4.f,tileSize.y});
    hitbox.setPoint(2,{tileSize.x/4.f,tileSize.y});
    hitbox.setRotation(rotation);

    //set up center
    center=sf::Vector2f{tileSize.x/2.f,tileSize.y/2.f};
    hitbox.setOrigin(center);

    textureBox={0.f,tileSize.y/2.f,tileSize.x,tileSize.y/2.f};

    setPosition(posT);

    //properties
    deadly=true;
}

SpikeFloor::SpikeFloor(const sf::Vector2f& posT, float rotationT,const sf::Vector2f& tileSize){
    rotation=rotationT;
    type=ObjectType::spikeFloor;

    //create hitbox
    hitbox.setPointCount(4);
    hitbox.setPoint(0,{0,(tileSize.y*3)/4});
    hitbox.setPoint(1,{tileSize.x,(tileSize.y*3)/4});
    hitbox.setPoint(2,{tileSize.x,tileSize.y});
    hitbox.setPoint(3,{0,tileSize.y});
    hitbox.setRotation(rotation);
    hitbox.setRotation(rotation);

    //set up center
    center=sf::Vector2f{tileSize.x/2.f,tileSize.y/2.f};
    hitbox.setOrigin(center);
    textureBox={0.f,0.f,tileSize.x,tileSize.y};

    setPosition(posT);

    //properties
    deadly=true;
}

Platform::Platform(const sf::Vector2f& posT, float rotationT,const sf::Vector2f& tileSize){
    rotation=rotationT;
    type=ObjectType::platform;

    //create hitbox
    makeIntoBox({tileSize.x,tileSize.y/2.f},hitbox);
    hitbox.setRotation(rotation);

    //set up center
    center=sf::Vector2f{tileSize.x/2.f,tileSize.y/2.f};
    hitbox.setOrigin(center);
    textureBox={0.f,0.f,tileSize.x,tileSize.y/2.f};

    setPosition(posT);

    //properties
    solid=true;
}

CubePortal::CubePortal(const sf::Vector2f& posT, float rotationT,const sf::Vector2f& tileSize){
    rotation=rotationT;
    type=ObjectType::portalCube;

    //create hitbox
    hitbox.setPointCount(4);
    hitbox.setPoint(0,{0,-tileSize.y});
    hitbox.setPoint(1,{tileSize.x,-tileSize.y});
    hitbox.setPoint(2,{tileSize.x,tileSize.y*2.f});
    hitbox.setPoint(3,{0,tileSize.y*2.f});
    hitbox.setRotation(rotation);

    //set up center
    center=sf::Vector2f{tileSize.x/2.f,tileSize.y*1.5f};
    hitbox.setOrigin(center);
    textureBox={0.f,-tileSize.y,tileSize.x,tileSize.y*3.f};

    setPosition(posT);

    //properties
    interactible=true;
}

ShipPortal::ShipPortal(const sf::Vector2f& posT, float rotationT,const sf::Vector2f& tileSize){
    rotation=rotationT;
    type=ObjectType::portalShip;

    //create hitbox
    hitbox.setPointCount(4);
    hitbox.setPoint(0,{0,-tileSize.y});
    hitbox.setPoint(1,{tileSize.x,-tileSize.y});
    hitbox.setPoint(2,{tileSize.x,tileSize.y*2.f});
    hitbox.setPoint(3,{0,tileSize.y*2.f});
    hitbox.setRotation(rotation);

    //set up center
    center=sf::Vector2f{tileSize.x/2.f,tileSize.y*1.5f};
    hitbox.setOrigin(center);
    textureBox={0.f,-tileSize.y,tileSize.x,tileSize.y*3.f};

    setPosition(posT);

    //properties
    interactible=true;
}

JumpPadYellow::JumpPadYellow(const sf::Vector2f& posT, float rotationT,const sf::Vector2f& tileSize){
    rotation=rotationT;
    type=ObjectType::jumpPadYellow;

    //create hitbox
    hitbox.setPointCount(4);
    hitbox.setPoint(0,{0,(tileSize.y*3)/4});
    hitbox.setPoint(1,{tileSize.x,(tileSize.y*3)/4});
    hitbox.setPoint(2,{tileSize.x,tileSize.y});
    hitbox.setPoint(3,{0,tileSize.y});
    hitbox.setRotation(rotation);

    //set up center
    center=sf::Vector2f{tileSize.x/2.f,tileSize.y/2.f};
    hitbox.setOrigin(center);
    textureBox={0.f,0.f,tileSize.x,tileSize.y};

    setPosition(posT);

    //properties
    interactible=true;
}

OrbYellow::OrbYellow(const sf::Vector2f& posT, float rotationT,const sf::Vector2f& tileSize){
    rotation=rotationT;
    type=ObjectType::orbYellow;

    //create hitbox
    makeIntoBox({tileSize.x,tileSize.y},hitbox);
    hitbox.setRotation(rotation);

    //set up center
    center=sf::Vector2f{tileSize.x/2.f,tileSize.y/2.f};
    hitbox.setOrigin(center);
    textureBox={0.f,0.f,tileSize.x,tileSize.y};

    setPosition(posT);

    //properties
    interactible=true;
}

Coin::Coin(const sf::Vector2f& posT, float rotationT,const sf::Vector2f& tileSize, int numerMonety){
    rotation=rotationT;
    type=ObjectType::coin;
    któraMoneta=numerMonety;
    //create hitbox
    makeIntoBox(tileSize,hitbox);
    hitbox.setRotation(rotation);
    hitbox.setFillColor(sf::Color::Yellow);
    //set up center
    center=sf::Vector2f{tileSize.x/2.f,tileSize.y/2.f};
    hitbox.setOrigin(center);

    textureBox={0.f,0.f,tileSize.x,tileSize.y};
    
    setPosition(posT);

    //properties
    interactible=true;
}