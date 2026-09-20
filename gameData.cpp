#include <SFML/Graphics.hpp>
#include <string>
#include <vector>
#include <cmath>

#include "gameData.h"
#include "gameplayManager.h"
#include "visualManager.h"

GameData::GameData(){
    
}

MainGameElements::MainGameElements() 
: window(sf::VideoMode(windowSizeX, windowSizeY), "GeometryDash", sf::Style::Default){

}