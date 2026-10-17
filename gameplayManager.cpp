#include <SFML/Graphics.hpp>
#include <string>
#include <vector>
#include <cmath>

#include "gameplayManager.h"
#include "playerManager.h"
#include "levelManager.h"

GameplayManager::GameplayManager(){

}

void GameplayManager::update(float dt){
    if(!playerManager.alive){
        playerManager.reset();
        levelManager.resetLevel();
    }

    levelManager.przesunWszstkoWLewo(dt);
    playerManager.update(dt, levelManager.objects);
}