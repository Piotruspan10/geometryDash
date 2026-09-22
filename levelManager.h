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

#include "objects.h"

#pragma once

//ogarnia wszystko związane z poziomem
class LevelManager{
    public:
    sf::Vector2f tileSize{30.f,30.f};
        //zapisuje poziom w tabeli stringów
        void readLevel(std::fstream& LevelTxt, std::vector<std::string>& levelPatern);

};