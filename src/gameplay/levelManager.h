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
#include "../helper/commonValues.h"

struct cosDoBlokuw{
   float rodzaj;
   float obrut;
};

#pragma once

struct cosZBlokuw
{
    int blok;
    float obrut;
};


//ogarnia wszystko związane z poziomem
class LevelManager{
    public:
        //okienko
        sf::RenderWindow& window;

        //załadowane pliki poziomów
        std::vector<std::string> levelFiles;
        
        //na jakim dystansie spawnować nową kolumnę
        int spawnNewColumnDistance=0;
        //jak daleko jestes w poziomie
        float levelProgress = 0.f;
        //wielkość bloku
        sf::Vector2f tileSize{64.f,64.f};
        //zapisuje kolumny które robi createObject
        std::vector<std::unique_ptr<BaseObject>> objects;
        //mapa poziomu w intach

        std::vector<std::vector<cosZBlokuw>> LevelTemplate;

        float levelSpeed=500;
        //ile kolumn już jest pojawione
        int pojawionaKolumna=0;

        //the top of the level
        float levelTop = 0.f;
        //the bottom of the level, set while loading level
        float levelBottom = 0.f;


        //kiedy skończyć level
        float endLevelDistance=0;
        //czy poziom się skończył
        bool levelEnded=false;

        //kiedy despawnować obiekty
        float objectDespawnDistance = -64;


        const float earlyObjectSpawnDistance = CONST::windowSizeX + tileSize.x;

        //załaduj wszystkie pliki poziomów do wektora levelFiles
        void loadLevelFiles();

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

        void przesunWszystkoWLewo(float dt);

        void createReszteLevela();

        void usunNiepotrzebnyLevel();

        void ruszanieKamerą(float dt);



        //resetuje level
        void resetLevel();


        LevelManager(sf::RenderWindow& windowT);
};
