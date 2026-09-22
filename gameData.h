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

#pragma once

struct GameData{
    GameplayManager gameplayManager;
    VisualManager visualManager;

    //temporary
    std::vector<std::unique_ptr<BaseObject>> obj;
    
    GameData();
};

struct MainGameElements{
    bool debugMode =  false;
    static constexpr int framerate = 60;
    static constexpr float windowSizeX=1280;
    static constexpr float windowSizeY=720;

    sf::RenderWindow window;
    sf::Font font;

    MainGameElements();
};