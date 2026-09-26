#include <SFML/Graphics.hpp>
#include <string>
#include <vector>
#include <cmath>

#include "gameplayManager.h"
#include "visualManager.h"
#include "commonValues.h"
#include "menuManager.h"

MenuManager::MenuManager(GameplayManager& gameplayManagerT,VisualManager& visualManagerT,GameState& gameStateT)
        : gameplayManager(gameplayManagerT),
            visualManager(visualManagerT),
            gameState(gameStateT) {

}