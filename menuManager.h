#include <SFML/Graphics.hpp>
#include <string>
#include <vector>
#include <cmath>

#include "gameplayManager.h"
#include "visualManager.h"
#include "commonValues.h"

#pragma once

//klasa menu by można byłą ją raz zrobić i potem się nie martić o tworzenie nowych menu
class BaseMenu{
    public:
    sf::Vector2i menuPos{0,0};
    sf::Vector2i buttonCount{1,1};
};

class MenuManager{
    public:
    GameplayManager& gameplayManager;
    VisualManager& visualManager;
    GameState& gameState;

    MenuManager(GameplayManager& gameplayManagerT,VisualManager& visualManagerT,GameState& gameStateT);
};