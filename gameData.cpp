#include <SFML/Graphics.hpp>
#include <string>
#include <vector>
#include <cmath>

#include "gameData.h"
#include "gameplayManager.h"
#include "visualManager.h"
#include "commonValues.h"

GameData::GameData(){
    
}

MainGameElements::MainGameElements() 
: window(sf::VideoMode(CONST::windowSizeX, CONST::windowSizeY), "GeometryDash", sf::Style::Default){

}