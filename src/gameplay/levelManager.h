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

#include "nlohmann/json.hpp"
#include "objects.h"
#include "../helper/commonValues.h"


#pragma once

struct cosDoBlokuw{
   int rodzaj=0;
   float obrut=0;
};

struct Save{
    std::string tag;
    int procentPrzejścia;
    std::vector<bool> monety = std::vector<bool>(3, false);
    std::string nazwa="";
};



//ogarnia wszystko związane z poziomem
class LevelManager{
    public:
        //okienko
        sf::RenderWindow& window;

        //załadowane pliki poziomów (pierwszy to string drugi to tag)
        std::vector<std::pair<std::string,std::string>> levelFiles;
        
        //na jakim dystansie spawnować nową kolumnę
        int spawnNewColumnDistance=0;
        //jak daleko jestes w poziomie
        float levelProgress = 0.f;
        //wielkość bloku
        sf::Vector2f tileSize{64.f,64.f};
        //zapisuje kolumny które robi createObject
        std::vector<std::unique_ptr<BaseObject>> objects;
        //mapa poziomu w intach

        std::vector<std::vector<cosDoBlokuw>> LevelTemplate;

        std::vector<Save> zapisyPoziomów;

        std::vector<bool> vMonety=std::vector<bool>(3, false);


        float levelSpeed=600;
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


        std::string tagAktualnegoLevela;

        int monety=0, któraMoneta=0;


        const float earlyObjectSpawnDistance = CONST::windowSizeX + tileSize.x;

        //załaduj wszystkie pliki poziomów do wektora levelFiles
        void loadLevelFiles();

        void zróbNowyTag(nlohmann::json data);

        //podzespół readLevel
        void stringToVector(const std::vector<std::string>& LevelLine);
    
        //zapisuje poziom w tabeli stringów !!!
        void readLevel(const std::string& fileName);
        //zmienia int na blok
        void createObject(int nr,float ob,const sf::Vector2f& xy);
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

        void SprawdzCzyIstniejeZapis();
        void zapisPoŚmierci(int procent, std::vector<bool>monety);
        void wczytajStatyLevela();
        void zapiszStatyLevela();
        void wczytajStatystykiLeveli();


        //resetuje level
        void resetLevel();


        LevelManager(sf::RenderWindow& windowT);
};
