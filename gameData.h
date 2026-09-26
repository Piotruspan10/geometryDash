//////////////////////////////////////////
//  GAMEDATA
//  -najbardziej ogólne dany gry
//
//  -posiada gameplayManager, visualManager
//////////////////////////////////////////

#include <SFML/Graphics.hpp>
#include <string>
#include <vector>
#include <cmath>

#include "gameplayManager.h"
#include "visualManager.h"
#include "menuManager.h"
#include "commonValues.h"

#pragma once

struct GameData{
    GameplayManager gameplayManager;
    VisualManager visualManager;
    MenuManager menuManager;

    GameState gameState = GameState::mainMenu;

    //temporary
    std::vector<std::unique_ptr<BaseObject>> obj;
    
    GameData();
};

struct MainGameElements{
    bool debugMode =  false;
    static constexpr int framerate = 60;

    sf::RenderWindow window;
    sf::Font font;

    MainGameElements();
};