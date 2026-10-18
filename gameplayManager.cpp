#include <SFML/Graphics.hpp>
#include <string>
#include <vector>
#include <cmath>

#include "gameplayManager.h"
#include "playerManager.h"
#include "levelManager.h"

GameplayManager::GameplayManager(GameState& gamestateT,sf::RenderWindow& windowT) :
    gamestate(gamestateT),
    levelManager(windowT){

}

void GameplayManager::update(float dt){
    if(gamestate != GameState::gameplay) return;

    if(!playerManager.alive){
        playerManager.reset();
        levelManager.resetLevel();
    }

    if(!levelManager.levelEnded){
        levelManager.updateLevel(dt);
        playerManager.update(dt, levelManager.objects);
    }
    else{
        gamestate = GameState::mainMenu;
    }
}