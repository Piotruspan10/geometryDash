//////////////////////////////////////////
//  GAMEPLAY
//  -sama logika gry
//
//  -posiada player manager i level manager
//////////////////////////////////////////

#include <SFML/Graphics.hpp>
#include <string>
#include <vector>
#include <cmath>

#include "playerManager.h"
#include "levelManager.h"
#include "../sound/musicManager.h"

#pragma once

//ogarnia całą logikę
class GameplayManager{
    public:
    PlayerManager playerManager;
    LevelManager levelManager;
    MusicManager& musicManager;

    GameState& gamestate;

    const float cameraBoundry = levelManager.tileSize.y * 3.f;

    void updateCameraY(float targetY, float levelTop, float levelBottom);

    //check all interactible objects for their effects
    void checkInteractibleObjects();

    void update(float dt);

    void startLevel(int index);

    GameplayManager(GameState& gamestateT,sf::RenderWindow& windowT,MusicManager& musicManagerT);
};