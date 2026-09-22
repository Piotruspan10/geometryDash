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

        //podzespół readLevel
        void stringToVector(std::vector<std::string>& LevelLine, std::vector<std::vector<int>>& levelTemplate);


        //zapisuje poziom w tabeli stringów
        void readLevel(std::fstream& LevelTxt, std::vector<std::vector<int>>& LevelTemplate);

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
};

//podstawowa ściana
struct Block : BaseObject{
    ObjectType type = ObjectType::block;
};