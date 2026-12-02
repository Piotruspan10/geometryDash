#include <SFML/Graphics.hpp>
#include <string>
#include <vector>
#include <cmath>

#include "gameData.h"
#include "gameplay/gameplayManager.h"
#include "visual/visualManager.h"
#include "helper/commonValues.h"
#include "sound/musicManager.h"

GameData::GameData(sf::RenderWindow& window)
    : gameplayManager{gameState,window,musicManager},
    visualManager{gameplayManager,gameState,menuManager,window}{
    
}

MainGameElements::MainGameElements() 
: window(sf::VideoMode(CONST::windowSizeX, CONST::windowSizeY), "GeometryDash", sf::Style::Default){
    
}