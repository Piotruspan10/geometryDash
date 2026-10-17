#include <SFML/Graphics.hpp>
#include <string>
#include <vector>
#include <cmath>
#include <fstream>
#include <algorithm>

#include "levelManager.h"
#include "objects.h"

LevelManager::LevelManager(){

}

#pragma region Mapa
void LevelManager::stringToVector(const std::vector<std::string>& LevelPatern){
        int maxSize=0;
    for(const auto&s : LevelPatern){
        maxSize=std::max(maxSize,int(s.size()));
    }
    LevelTemplate.resize(maxSize);
    for(int x=0; x<=LevelPatern.size()-1; x++){
        std::string tymczasowy;
        int LiczpaLiczb=0;
        for(int j=0; j<=LevelPatern[x].size()-1; j++){
            if(LevelPatern[x][j]==','){
                LevelTemplate[LiczpaLiczb].push_back(std::stoi(tymczasowy));
                tymczasowy="";
                LiczpaLiczb++;
            }
            else{
                tymczasowy+=LevelPatern[x][j];
            }
        }
    }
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

void LevelManager::createObject(int nr,const sf::Vector2f& xy){
    if(nr==0){
        return;
    }
    else if(nr==1){
        objects.push_back(std::make_unique<Block>(xy, 0, tileSize));
    }
    else if(nr==2){
        objects.push_back(std::make_unique<Spike>(xy, 0, tileSize));
    }
}

//wkładać kolumne
void LevelManager::createColumn(int x){
    if(pojawionaKolumna>=LevelTemplate.size()){
        return;
    }
    for(int y=0, wiersz=0; y<LevelTemplate[x].size(); y++, wiersz++){   
        sf::Vector2f xy{x*(tileSize.x),tileSize.y*wiersz};
        createObject(LevelTemplate[x][y], xy);
    }
    pojawionaKolumna++;
}
void LevelManager::createColumn2(int x){
    if(pojawionaKolumna>=LevelTemplate.size()){
        return;
    }
    for(int y=0, wiersz=0; y<LevelTemplate[x].size(); y++, wiersz++){   
        sf::Vector2f xy{earlyObjectSpawnDistance-(levelProgress-ii),tileSize.y*wiersz};
        createObject(LevelTemplate[x][y], xy);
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
    ii=levelProgress;
    
}

void LevelManager::createReszteLevela(){
    
    if(ii<=levelProgress){
        createColumn2(pojawionaKolumna);
        ii+=tileSize.x;
    }
}

void LevelManager::przesunWszstkoWLewo(float dt){
    for(int x=0; x<=objects.size()-1; x++){
        objects[x]->pos.x =objects[x]->pos.x - (dt*levelSpit);
        objects[x]->hitbox.setPosition(objects[x]->pos);
    }
}

void LevelManager::usuńLevel(){
    objects.erase(
        std::remove_if(objects.begin(), objects.end(),
            [](const std::unique_ptr<BaseObject>& object) {
                return object->pos.x <= -64.f;
            }),
        objects.end()
    );
}

void LevelManager::ruszanieKamerą(sf::View& camera, float dt){
    if(pojawionaKolumna==LevelTemplate.size()){
        //rusz kamerą w lewo
    }
}
#pragma endregion
#pragma endregion


void LevelManager::resetLevel(){
    objects.clear();
    levelProgress = 0.f;
    pojawionaKolumna=0;
    createPierwszyEkran();
    
    
}

void LevelManager::updateLevel(float dt){
    
    createReszteLevela();
    przesunWszstkoWLewo(dt);
    levelProgress+=levelSpit*dt;
    usuńLevel();
}