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

#include "gameplay/gameplayManager.h"
#include "sound/musicManager.h"
#include "visual/visualManager.h"
#include "visual/menuManager.h"
#include "helper/commonValues.h"

#pragma once

struct GameData{
    GameState gameState = GameState::mainMenu;

    MusicManager musicManager;
    GameplayManager gameplayManager;
    MenuManager menuManager{gameplayManager,gameState};
    VisualManager visualManager;


    GameData(sf::RenderWindow& window);
};

struct MainGameElements{
    bool debugMode =  false;
    static constexpr int framerate = 60;

    sf::RenderWindow window;
    MainGameElements();
};