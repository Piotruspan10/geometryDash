#include <SFML/Graphics.hpp>
#include <string>
#include <vector>
#include <cmath>
#include <fstream>

#include "objects.h"

Block::Block(const sf::Vector2f& posT, float rotationT,const sf::Vector2f& tileSize){
    pos=posT;
    rotation=rotationT;
    type=ObjectType::block;

    hitbox.setPointCount(4);
    hitbox.setPoint(0,{0,0});
    hitbox.setPoint(1,{tileSize.x,0});
    hitbox.setPoint(2,{tileSize.x,tileSize.y});
    hitbox.setPoint(3,{0,tileSize.y});
    hitbox.setPosition(pos);

    solid=true;
}

Spike::Spike(const sf::Vector2f& posT, float rotationT,const sf::Vector2f& tileSize){
    pos=posT;
    rotation=rotationT;
    type=ObjectType::spike;

    hitbox.setPointCount(3);
    hitbox.setPoint(0,{tileSize.x/2.f,0});
    hitbox.setPoint(1,{tileSize.x,tileSize.y});
    hitbox.setPoint(2,{0,tileSize.y});
    hitbox.setPosition(pos);
    
    deadly=true;
}

ShortSpike::ShortSpike(const sf::Vector2f& posT, float rotationT,const sf::Vector2f& tileSize){
    pos=posT;
    rotation=rotationT;
    type=ObjectType::shortSpike;

    hitbox.setPointCount(3);
    hitbox.setPoint(0,{tileSize.x/2.f,tileSize.y/2.f});
    hitbox.setPoint(1,{tileSize.x,tileSize.y});
    hitbox.setPoint(2,{0,tileSize.y});
    hitbox.setPosition(pos);
    
    deadly=true;
}

CubePortal::CubePortal(const sf::Vector2f& posT, float rotationT,const sf::Vector2f& tileSize){
    pos=posT;
    rotation=rotationT;
    type=ObjectType::portalCube;

    hitbox.setPointCount(4);
    hitbox.setPoint(0,{0,0});
    hitbox.setPoint(1,{tileSize.x,0});
    hitbox.setPoint(2,{tileSize.x,tileSize.y*2.f});
    hitbox.setPoint(3,{0,tileSize.y*2.f});
    hitbox.setPosition(pos);

    interactible=true;

    //TEMP
    hitbox.setFillColor(sf::Color::Green);
}

ShipPortal::ShipPortal(const sf::Vector2f& posT, float rotationT,const sf::Vector2f& tileSize){
    pos=posT;
    rotation=rotationT;
    type=ObjectType::portalShip;

    hitbox.setPointCount(4);
    hitbox.setPoint(0,{0,0});
    hitbox.setPoint(1,{tileSize.x,0});
    hitbox.setPoint(2,{tileSize.x,tileSize.y*2.f});
    hitbox.setPoint(3,{0,tileSize.y*2.f});
    hitbox.setPosition(pos);

    interactible=true;

     //TEMP
    hitbox.setFillColor(sf::Color::Green);
}