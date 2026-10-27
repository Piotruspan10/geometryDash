#include <SFML/Graphics.hpp>
#include <string>
#include <vector>
#include <cmath>

#include "../gameplay/gameplayManager.h"
#include "../helper/commonValues.h"
#include "menuManager.h"

MenuManager::MenuManager(GameplayManager& gameplayManagerT,GameState& gameStateT)
        : gameplayManager(gameplayManagerT),
            gameState(gameStateT) {

}