#include <SFML/Graphics.hpp>
#include <string>
#include <vector>
#include <cmath>
#include <fstream>

#include "levelManager.h"
#include "objects.h"

void LevelManager::readLevel(std::fstream& LevelTxt, std::vector<std::string>& levelPatern){
    std::string levelLine;
    while(std::getline(LevelTxt, levelLine)){
        levelPatern.push_back(levelLine);
    }
}