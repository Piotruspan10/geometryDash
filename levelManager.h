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
        //jak daleko jestes w poziomie
        float levelProgress = 0.f;
        //jeśli to widzisz to to usuń bo to nic nierobi
        std::vector<std::vector<int>> levelObjectsCodes;
        //wielkość bloku
        sf::Vector2f tileSize{52.f,52.f};
        //zapisuje kolumny które robi createObject
        std::vector<std::unique_ptr<BaseObject>> objects;
        //mapa poziomu w intach
        std::vector<std::vector<int>> LevelTemplate;

        const float earlyObjectSpawnDistance = CONST::windowSizeX - (tileSize.x*2);

        //podzespół readLevel
        void stringToVector(const std::vector<std::string>& LevelLine);
    
        //zapisuje poziom w tabeli stringów !!!
        void readLevel(const std::string& fileName);
        //zmienia int na blok
        void createOject(int nr,const sf::Vector2f& xy);
        //robi kolumne za pomocą createObject
        void createColumn(int x);

<<<<<<< HEAD
        void createPierwszyEkran();

        void przesunWszstkoWLewo();

=======
        //resetuje level
        void resetLevel();
>>>>>>> fb60c02d0410a12612a8312b51e6a9380324cf47

        LevelManager();
};
