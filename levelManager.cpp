#include <SFML/Graphics.hpp>
#include <string>
#include <vector>
#include <cmath>
#include <fstream>

#include "levelManager.h"
#include "objects.h"

LevelManager::LevelManager(){

}

#pragma region Mapa
void LevelManager::stringToVector(const std::vector<std::string>& LevelPatern){
    LevelTemplate.resize(LevelPatern.size());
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

void LevelManager::createOject(int nr,const sf::Vector2f& xy){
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
    for(int y=0, wiersz=0; y<LevelTemplate[x].size(); y++, wiersz++){   
        sf::Vector2f xy{x*(tileSize.x),tileSize.y*wiersz};
        createOject(LevelTemplate[x][y], xy);
    }
}

<<<<<<< HEAD
void LevelManager::createPierwszyEkran(){
    for(int x=0; x<LevelTemplate.size(); x++){
        if(x<=CONST::windowSizeX/tileSize.x){
            createColumn(x);
        }
    }
}

#pragma endregion

void LevelManager::przesunWszstkoWLewo(){
    for(int x=0; x<=objects.size()-1; x++){
        objects[x]->pos.x--;
        objects[x]->hitbox.setPosition(objects[x]->pos);
    }
}
=======
void LevelManager::resetLevel(){
    objects.clear();
}

#pragma endregion
>>>>>>> fb60c02d0410a12612a8312b51e6a9380324cf47
