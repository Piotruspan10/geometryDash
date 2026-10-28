#include <SFML/Graphics.hpp>
#include <string>
#include <vector>
#include <cmath>
#include <functional>

#include "../gameplay/gameplayManager.h"
#include "../helper/commonValues.h"
#include "menuManager.h"

MenuButton::MenuButton(int myIndexT, const sf::Vector2f& posT, const sf::Vector2f& sizeT, const std::function<void()>& onClickT)
        : pos(posT),
            onClick(onClickT),
            myIndex(myIndexT) {

    shape.setSize(sizeT);
    shape.setPosition(pos-shape.getPosition()/2.f);
}

void MenuButton::setPosition(const sf::Vector2f& posT) {
    pos = posT;
    shape.setPosition(pos-shape.getPosition()/2.f);
}

void BaseMenu::addButton(const sf::Vector2f& posT, const sf::Vector2f& sizeT, const std::function<void()>& onClickT) {
    buttons.emplace_back(static_cast<int>(buttons.size()), posT, sizeT, onClickT);
}

MenuManager::MenuManager(GameplayManager& gameplayManagerT,GameState& gameStateT)
        : gameplayManager(gameplayManagerT),
            gameState(gameStateT) {

}

void MenuManager::createMainMenu() {
}

void MenuManager::createSkinMenu() {
}

void MenuManager::createLevelMenu() {
}

void MenuManager::createSettingsMenu() {
}

void MenuManager::createPausesMenu() {
}