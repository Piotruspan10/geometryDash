#include <SFML/Graphics.hpp>
#include <string>
#include <vector>
#include <cmath>
#include <fstream>
#include <algorithm>
#include <filesystem>

#include "levelManager.h"
#include "objects.h"

LevelManager::LevelManager(sf::RenderWindow& windowT) :
    window(windowT){

}

void LevelManager::loadLevelFiles(){
    levelFiles.clear();
    for(const auto& f : findFiles("assets/levels",".txt")){
        levelFiles.push_back(f.string());
    }
    std::sort(levelFiles.begin(),levelFiles.end());
}

#pragma region Mapa
void LevelManager::stringToVector(const std::vector<std::string>& LevelPatern){
    LevelTemplate.clear();
    int maxSize=0;
    int licznikDoCzegoś=0;
    for(const auto& s : LevelPatern){
        maxSize=std::max(maxSize,int(s.size()));
    }
    LevelTemplate.resize(maxSize/2.f + 1);
    for(int x=0; x<=LevelPatern.size()-1; x++){
        std::string tymczasowy;
        int LiczpaLiczb=0;
        for(int j=0; j<=LevelPatern[x].size()-1; j++){
            cosDoBlokuw lepszyTymczasowy;
            int licznikDoTestów=0;
            if(LevelPatern[x][j]==','){
                if(licznikDoCzegoś>=1){
                    lepszyTymczasowy.obrut=0;
                    LevelTemplate[LiczpaLiczb][licznikDoTestów].obrut=lepszyTymczasowy.obrut;
                    
                    LiczpaLiczb++;
                    licznikDoCzegoś=0;
                    licznikDoTestów++;
                }
                
                lepszyTymczasowy.rodzaj=std::stof(tymczasowy);
                LevelTemplate[LiczpaLiczb].push_back(lepszyTymczasowy);
                licznikDoCzegoś++;
                tymczasowy="";

                
                
            }
            else if(LevelPatern[x][j]==';'){
                if(tymczasowy==""||tymczasowy==" ") tymczasowy="0";
                lepszyTymczasowy.obrut=std::stof(tymczasowy);
                LevelTemplate[LiczpaLiczb][licznikDoTestów].obrut=lepszyTymczasowy.obrut;
                
                tymczasowy="";
                LiczpaLiczb++;
                licznikDoCzegoś=0;
                licznikDoTestów++;
            }
            else{
                tymczasowy+=LevelPatern[x][j];
            }
        }
    }

    //kiedy skończyć level (mozńa zmieniać tą dodatnią wartość)
    endLevelDistance=(maxSize/2.f)*tileSize.x + 1210.f;

    levelBottom = tileSize.x * LevelPatern.size();
}

//wkładać nazwe pliku
void LevelManager::readLevel(const std::string& fileName){
    std::string levelLine;
    std::vector<std::string> levelPatern;
    std::ifstream LevelTxt;
    LevelTxt.open(fileName);
    while(std::getline(LevelTxt, levelLine)){
        levelPatern.push_back(levelLine);
    }
    stringToVector(levelPatern);
    LevelTxt.close();
}

void LevelManager::createObject(int nr,int ob,const sf::Vector2f& xy){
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