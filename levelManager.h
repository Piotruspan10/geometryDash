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
#include <memory>

#include "objects.h"
#include "commonValues.h"

#pragma once

//ogarnia wszystko związane z poziomem
class LevelManager{
    public:
        std::vector<std::vector<int>> levelObjectsCodes;
        sf::Vector2f tileSize{30.f,30.f};
        std::vector<std::unique_ptr<BaseObject>> objects;
        std::vector<std::vector<int>>& LevelTemplate;

        const float earlyObjectSpawnDistance = CONST::windowSizeX + (tileSize.x*2);

        //podzespół readLevel
        void stringToVector(const std::vector<std::string>& LevelLine, std::vector<std::vector<int>>& levelTemplate);
    
        //zapisuje poziom w tabeli stringów !!!
        void readLevel(const std::string& fileName, std::vector<std::vector<int>>& LevelTemplate);

        void createOject(int nr,const sf::Vector2f& xy);
        void createColumn(int x,const std::vector<std::vector<int>>& LevelTemplate);

    };
