#include <SFML/Graphics.hpp>
#include <string>
#include <vector>
#include <cmath>
#include <fstream>
#include <algorithm>
#include <filesystem>

#include <iostream>
#include "nlohmann/json.hpp"

#include "levelManager.h"
#include "objects.h"

LevelManager::LevelManager(sf::RenderWindow& windowT) :
    window(windowT){

}

void LevelManager::loadLevelFiles(){
    levelFiles.clear();
    for(const auto& f : findFiles("assets/levels",".json")){
        levelFiles.push_back(f.string());
    }
    std::sort(levelFiles.begin(),levelFiles.end());
}

#pragma region Mapa
void LevelManager::stringToVector(const std::vector<std::string>& LevelPatern){
    LevelTemplate.clear();
    int maxColumns=0;
    for(const auto& s : LevelPatern){
        int columns=static_cast<int>(std::count(s.begin(),s.end(),','));
        if(!s.empty() && s.back()!=','){
            columns++;
        }
        maxColumns=std::max(maxColumns,columns);
    }
    LevelTemplate.resize(maxColumns);
    for(int x=0; x<LevelPatern.size(); x++){
        std::string tymczasowy;
        int LiczpaLiczb=0;
        cosDoBlokuw lepszyTymczasowy;
        for(int j=0; j<LevelPatern[x].size(); j++){
            
            if(LevelPatern[x][j]==','){
                lepszyTymczasowy.rodzaj=std::stoi(tymczasowy);
                LevelTemplate[LiczpaLiczb].push_back(lepszyTymczasowy);
                tymczasowy="";
                LiczpaLiczb++;
                lepszyTymczasowy.obrut=0;
                
            }
            else if(LevelPatern[x][j]>='a' && LevelPatern[x][j]<='z'){
                lepszyTymczasowy.obrut=(LevelPatern[x][j]-'a')*15;
            }
            else if(LevelPatern[x][j]>='A' && LevelPatern[x][j]<='Z'){
                lepszyTymczasowy.obrut=(LevelPatern[x][j]-'A')*15;
            }
            else if(LevelPatern[x][j]>='0' && LevelPatern[x][j]<='9'){
                tymczasowy+=LevelPatern[x][j];
            }
            else tymczasowy="";
        }
    }

    //kiedy skończyć level (mozńa zmieniać tą dodatnią wartość)
    endLevelDistance=maxColumns*tileSize.x + 1210.f;

    levelBottom = tileSize.x * LevelPatern.size();
}

//wkładać nazwe pliku
void LevelManager::readLevel(const std::string& fileName){
    std::string levelLine;
    nlohmann::json data;
    std::ifstream LevelTxt;


    LevelTxt.open(fileName);
    LevelTxt >> data;

    std::vector<std::string> levelPatern;
    for (const auto& row : data["poziom"]) {
        std::string line;
        for (const auto& tile : row) {
            line += std::to_string(tile.get<int>()) + ",";
        }
        levelPatern.push_back(line);
    }
    stringToVector(levelPatern);
    LevelTxt.close();
}

void LevelManager::createObject(int nr,float ob,const sf::Vector2f& xy){
    if(nr==0){
        return;
    }
    else if(nr==int(ObjectType::block)){
        objects.push_back(std::make_unique<Block>(xy, ob, tileSize));
    }
    else if(nr==int(ObjectType::spike)){
        objects.push_back(std::make_unique<Spike>(xy, ob, tileSize));
    }
    else if(nr==int(ObjectType::shortSpike)){
        objects.push_back(std::make_unique<ShortSpike>(xy, ob, tileSize));
    }
    else if(nr==int(ObjectType::spikeFloor)){
        objects.push_back(std::make_unique<SpikeFloor>(xy, ob, tileSize));
    }
    else if(nr==int(ObjectType::platform)){
        objects.push_back(std::make_unique<Platform>(xy, ob, tileSize));
    }
    else if(nr==int(ObjectType::portalCube)){
        objects.push_back(std::make_unique<CubePortal>(xy, ob, tileSize));
    }
    else if(nr==int(ObjectType::portalShip)){
        objects.push_back(std::make_unique<ShipPortal>(xy, ob, tileSize));
    }
    else if(nr==int(ObjectType::jumpPadYellow)){
        objects.push_back(std::make_unique<JumpPadYellow>(xy, ob, tileSize));
    }
    else if(nr==int(ObjectType::orbYellow)){
        objects.push_back(std::make_unique<OrbYellow>(xy, ob, tileSize));
    }
}

//wkładać kolumne
void LevelManager::createColumn(int x){
    if(pojawionaKolumna>=LevelTemplate.size()){
        return;
    }
    for(int y=0, wiersz=0; y<LevelTemplate[x].size(); y++, wiersz++){   
        sf::Vector2f xy{x*(tileSize.x),tileSize.y*wiersz};
        createObject(LevelTemplate[x][y].rodzaj, LevelTemplate[x][y].obrut, xy);
    }
    pojawionaKolumna++;
}
void LevelManager::createColumn2(int x){
    if(pojawionaKolumna>=LevelTemplate.size()){
        return;
    }
    for(int y=0, wiersz=0; y<LevelTemplate[x].size(); y++, wiersz++){   
        sf::Vector2f xy{earlyObjectSpawnDistance-(levelProgress-spawnNewColumnDistance),tileSize.y*wiersz};
        createObject(LevelTemplate[x][y].rodzaj, LevelTemplate[x][y].obrut, xy);
    }
    pojawionaKolumna++;
}


#pragma region Level
void LevelManager::createPierwszyEkran(){
    for(int x=0; x<LevelTemplate.size(); x++){
        if(x<=CONST::windowSizeX/tileSize.x){
            createColumn(x);
        }
    }
    levelProgress=pojawionaKolumna*tileSize.x;
    spawnNewColumnDistance=levelProgress;
    
}

void LevelManager::createReszteLevela(){
    
    if(spawnNewColumnDistance<=levelProgress){
        createColumn2(pojawionaKolumna);
        spawnNewColumnDistance+=tileSize.x;
    }
}

void LevelManager::przesunWszystkoWLewo(float dt){
    for(auto& o : objects){
        o->setPosition(sf::Vector2f{o->getPos().x - dt*levelSpeed,o->getPos().y});
    }
}

void LevelManager::usunNiepotrzebnyLevel(){
    objects.erase(
        std::remove_if(objects.begin(), objects.end(),
            [this](const std::unique_ptr<BaseObject>& object) {
                return object->getPos().x <= objectDespawnDistance;
            }),
        objects.end()
    );
}

void LevelManager::ruszanieKamerą(float dt){
    if(pojawionaKolumna==LevelTemplate.size()){
        sf::View view = window.getView();
        view.setCenter(view.getCenter() - sf::Vector2f(levelSpeed * dt, 0.f));
        window.setView(view);
        objectDespawnDistance-=levelSpeed*dt;
    }
}
#pragma endregion
#pragma endregion
#pragma region Stats Of Levels

void LevelManager::vectorStringów(){
    
}

// wczytuje liczby i daje je do wektra(tu trzeba zapisać procent orzejścia, monety itp.)
void LevelManager::wczytajStatyLevela(int poziom){
    if(poziom<0) return;
    statystykiPozomu.resize(0);
    std::fstream statyLevela;
    statyLevela.open("assets/levels/staty/statystyki.txt");
    if(!statyLevela.is_open()) std::cout << "huj!";

    std::string linia;
    std::vector<std::string>linieLiń;
    while(std::getline(statyLevela, linia)){
        linieLiń.push_back(linia);
    }

    std::string tymczasowy;
    int lepszyTymczasowy;
    for(int j=0; j<linieLiń[poziom].size(); j++){
        if(linieLiń[poziom][j]==' '){
            lepszyTymczasowy=std::stoi(tymczasowy);
            statystykiPozomu.push_back(lepszyTymczasowy);
            tymczasowy="";
            lepszyTymczasowy=0;
        }
        else tymczasowy+=linieLiń[poziom][j];
    }
    // dodać edytowanie plików żeby zmieniać procenty

    statyLevela.close();
    statyLevela.clear();
}

// zrobić zapisywanie i nadpisywanie pliku z statystykami poziomów
void LevelManager::zapiszStatyLevela(int poziom){
    std::string linia;
    std::vector<std::string>linieLiń;
    std::fstream statyLevela;
    statyLevela.open("assets/levels/staty/statystyki.txt", std::ios::out);
    if(!statyLevela.is_open()) window.close();

    while(std::getline(statyLevela, linia)){
        linieLiń.push_back(linia);
    }

    for(int x=0; x<linieLiń.size(); x++){
        if(poziom-1!=x){

        }
    }

    statyLevela.close();
    statyLevela.clear();
}

void LevelManager::wczytajStatystykiLeveli(){

}
#pragma endregion






void LevelManager::resetLevel(){
    objects.clear();
    levelProgress = 0.f;
    pojawionaKolumna=0;
    levelEnded=false;
    createPierwszyEkran();
    objectDespawnDistance=-tileSize.x;
    window.setView(window.getDefaultView());
    
}

void LevelManager::updateLevel(float dt){
    if(levelProgress>endLevelDistance){
        levelEnded=true;
        objects.clear();
        return;
    }
    
    
    createReszteLevela();
    ruszanieKamerą(dt);
    przesunWszystkoWLewo(dt);
    levelProgress+=levelSpeed*dt;
    usunNiepotrzebnyLevel();
    
}