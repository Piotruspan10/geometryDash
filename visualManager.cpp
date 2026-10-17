#include <SFML/Graphics.hpp>
#include <string>
#include <vector>
#include <cmath>

#include "visualManager.h"
#include "gameplayManager.h"
#include "menuManager.h"
#include "commonValues.h"

GameVisualManager::GameVisualManager(GameplayManager& gameplayManagerT, GameState& gameStateT, sf::RenderWindow& windowT)
        : gameplayManager(gameplayManagerT),
            gameState(gameStateT),
            window(windowT) {
}

void GameVisualManager::drawLevelObjects(){
   for(auto& o : gameplayManager.levelManager.objects){
        window.draw(o->hitbox);
   }
}
void GameVisualManager::drawPlayer(){
    sf::ConvexShape debugShape;
    debugShape=gameplayManager.playerManager.hitbox;
    debugShape.setFillColor(sf::Color(200,50,50,80));
    window.draw(debugShape);

    debugShape=gameplayManager.playerManager.feetBox;
    debugShape.setFillColor(sf::Color(50,200,50,80));
    window.draw(debugShape);

    sf::CircleShape posPoint;
    posPoint.setRadius(2);
    posPoint.setOrigin(posPoint.getRadius(),posPoint.getRadius());
    posPoint.setFillColor(sf::Color(50,50,200));
    posPoint.setPosition(gameplayManager.playerManager.pos);
    window.draw(posPoint);
}

MenuVisualManager::MenuVisualManager(MenuManager& menuManagerT, sf::RenderWindow& windowT)
        : menuManager(menuManagerT),
          window(windowT) {
}

VisualManager::VisualManager(GameplayManager& gameplayManagerT,GameState& gameStateT, MenuManager& menuManagerT, sf::RenderWindow& windowT)
        : gameplayManager(gameplayManagerT),
            gameState(gameStateT),
            menuManager(menuManagerT),
            window(windowT),
            gameVisualManager(gameplayManager, gameState, window),
            menuVisualManager(menuManager, window) {
}
