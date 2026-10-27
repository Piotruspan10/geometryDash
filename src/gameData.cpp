#include <SFML/Graphics.hpp>
#include <string>
#include <vector>
#include <cmath>

#include "gameData.h"
#include "gameplay/gameplayManager.h"
#include "visual/visualManager.h"
#include "helper/commonValues.h"

GameData::GameData(sf::RenderWindow& window)
    : visualManager{gameplayManager,gameState,menuManager,window},
    gameplayManager{gameState,window}{
    
}

MainGameElements::MainGameElements() 
: window(sf::VideoMode(CONST::windowSizeX, CONST::windowSizeY), "GeometryDash", sf::Style::Default){
    
}