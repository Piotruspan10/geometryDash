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
    GameState gameState = GameState::mainMenu;
    
    GameplayManager gameplayManager;
    VisualManager visualManager;
    MenuManager menuManager{gameplayManager,visualManager,gameState};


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