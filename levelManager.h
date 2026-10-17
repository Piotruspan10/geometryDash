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
#include <algorithm>

#include "objects.h"
#include "commonValues.h"

#pragma once

//ogarnia wszystko związane z poziomem
class LevelManager{
    public:

        

        int ii=0;
        //jak daleko jestes w poziomie
        float levelProgress = 0.f;
        //jeśli to widzisz to to usuń bo to nic nierobi
        std::vector<std::vector<int>> levelObjectsCodes;
        //wielkość bloku
        sf::Vector2f tileSize{64.f,64.f};
        //zapisuje kolumny które robi createObject
        std::vector<std::unique_ptr<BaseObject>> objects;
        //mapa poziomu w intach
        std::vector<std::vector<int>> LevelTemplate;
        float levelSpit=400;
        int pojawionaKolumna=0;

        const float earlyObjectSpawnDistance = CONST::windowSizeX + tileSize.x;

        //podzespół readLevel
        void stringToVector(const std::vector<std::string>& LevelLine);
    
        //zapisuje poziom w tabeli stringów !!!
        void readLevel(const std::string& fileName);
        //zmienia int na blok
        void createObject(int nr,const sf::Vector2f& xy);
        //robi kolumne za pomocą createObject
        void createColumn(int x);
        //reszta levela
        void createColumn2(int x);

        void updateLevel(float dt);

        void createPierwszyEkran();

        void przesunWszstkoWLewo(float dt);

        void createReszteLevela();

        void usuńLevel();

        void ruszanieKamerą(sf::View& camera, float dt);


        //resetuje level
        void resetLevel();


        LevelManager();
};
