//////////////////////////////////////////
//  Level
//  -ładowanie poziomów, tworzenie obektów obiektów, ruszanie swiata
//
//  -posiada klasy wszystkich obektów
//////////////////////////////////////////

#include <SFML/Graphics.hpp>
#include <string>
#include <vector>
#include <cmath>
#include <fstream>

#pragma once

//ogarnia wszystko związane z poziomem
class LevelManager{
    public:
    sf::Vector2f tileSize{30.f,30.f};
        //zapisuje poziom w tabeli stringów
        void readLevel(std::fstream& LevelTxt, std::vector<std::string>& levelPatern);

};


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