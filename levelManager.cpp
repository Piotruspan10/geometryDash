#include <SFML/Graphics.hpp>
#include <string>
#include <vector>
#include <cmath>
#include <fstream>

#include "levelManager.h"
#include "objects.h"

void LevelManager::stringToVector(const std::vector<std::string>& LevelLine, std::vector<std::vector<int>>& levelTemplate){
    for(int x=0; x<=LevelLine.size()-1; x++){
        std::string tymczasowy;
        for(int j=0; j<=LevelLine[x].size()-1; j++){
            if(LevelLine[j][x]!=','){
                levelTemplate[x].push_back(std::stoi(tymczasowy));
                tymczasowy="";
            }
            else{
                tymczasowy+=LevelLine[x][j];
            }
        }
    }
}

void LevelManager::readLevel(const std::string& fileName, std::vector<std::vector<int>>& LevelTemplate){
    std::string levelLine;
    std::vector<std::string> levelPatern;
    std::ifstream LevelTxt;
    LevelTxt.open(fileName);
    while(std::getline(LevelTxt, levelLine)){
        levelPatern.push_back(levelLine);
        stringToVector(levelPatern,LevelTemplate);
    }
    LevelTxt.close();
}

void LevelManager::createOject(int nr,const sf::Vector2f& xy, int x, int y){
    if(nr==0){
        return;
    }
    else if(nr==1){
        objects[x][y]=(std::make_unique<Block>(xy, 0, tileSize));
    }
    else if(nr==2){
        objects[x][y]=(std::make_unique<Spike>(xy, 0, tileSize));
    }
    
}
void LevelManager::createTableObject(int x, int y,const std::vector<std::vector<int>>& LevelTemplate, int wiersz){
    sf::Vector2f xy{earlyObjectSpawnDistance,tileSize.y*wiersz};

        for(x=0;x<=LevelTemplate.size()-1;x++){
            createOject(LevelTemplate[x][y], xy, x, y);
            if(x==LevelTemplate.size()-1 & y<=LevelTemplate[x].size()-1){
                y++;
                x=0;
            }
        }

    
}




