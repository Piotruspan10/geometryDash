#include <SFML/Graphics.hpp>
#include <string>
#include <vector>
#include <cmath>
#include <fstream>

#include "levelManager.h"

void LevelManager::readLevel(std::fstream& LevelTxt, std::vector<std::string>& levelPatern){
    std::string levelLine;
    while(std::getline(LevelTxt, levelLine)){
        levelPatern.push_back(levelLine);
    }
}

Block::Block(const sf::Vector2f& posT, float rotationT,const sf::Vector2f& tileSize){
    pos=posT;
    rotation=rotationT;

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

    hitbox.setPointCount(3);
    hitbox.setPoint(0,{tileSize.x/2.f,0});
    hitbox.setPoint(1,{tileSize.x,tileSize.y});
    hitbox.setPoint(2,{0,tileSize.y});
    hitbox.setPosition(pos);

    deadly=true;
}