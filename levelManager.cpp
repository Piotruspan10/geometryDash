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
            if(LevelLine[x][j]!=','){
                levelTemplate[x].push_back(std::stoi(tymczasowy));
                tymczasowy="";
            }
            else{
                tymczasowy+=LevelLine[x][j];
            }
        }
    }
}

void LevelManager::readLevel(std::fstream& LevelTxt, std::vector<std::vector<int>>& LevelTemplate){
    std::string levelLine;
    std::vector<std::string> levelPatern;
    while(std::getline(LevelTxt, levelLine)){
        levelPatern.push_back(levelLine);
        stringToVector(levelPatern,LevelTemplate);
    }
}

