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

void MenuManager::setGameState(GameState stateT){
    switch (stateT)
    {
    case GameState::mainMenu:
        gameState=GameState::mainMenu;
        break;
    case GameState::levelSelect:
        gameState=GameState::levelSelect;
        gameplayManager.levelManager.loadLevelFiles();
        break;
    case GameState::settings:
        gameState=GameState::settings;
        break;
    case GameState::gameplay:
        gameState=GameState::gameplay;
        break;
    case GameState::skinMenu:
        gameState=GameState::skinMenu;
        break;
    default:
        gameState=stateT;
        break;
    }
}

void MenuManager::createMainMenu() {
    mainMenu.buttons.clear();
    mainMenu.addButton({680,390},{200,200}, [this]() {
        setGameState(GameState::levelSelect);
    });
    mainMenu.addButton({380,390},{100,100}, [this]() {
        setGameState(GameState::skinMenu);
    });
    mainMenu.addButton({980,390},{100,100}, [this]() {
        setGameState(GameState::settings);
    });
}

void MenuManager::createSkinMenu() {
}

void MenuManager::createLevelMenu() {
    levelMenu.buttons.clear();
    for(int i=0;i<gameplayManager.levelManager.levelFiles.size();i++){
        levelMenu.addButton({300,100+250*i},{680,200}, [this, i]() {
            gameplayManager.startLevel(i);
        });
    }
}

void MenuManager::createSettingsMenu() {
}

void MenuManager::createPausesMenu() {
}