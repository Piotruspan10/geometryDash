#include <SFML/Graphics.hpp>
#include <string>
#include <vector>
#include <cmath>

#include "gameplayManager.h"
#include "commonValues.h"
#include "menuManager.h"

MenuManager::MenuManager(GameplayManager& gameplayManagerT,GameState& gameStateT)
        : gameplayManager(gameplayManagerT),
            gameState(gameStateT) {

}