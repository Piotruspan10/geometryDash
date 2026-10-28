#include <SFML/Graphics.hpp>
#include <string>
#include <vector>
#include <cmath>
#include <functional>

#include "../gameplay/gameplayManager.h"
#include "../helper/commonValues.h"

#pragma once


struct MenuButton{
    sf::Vector2f pos;
    sf::RectangleShape shape;

    //what happens on button pressed
    std::function<void()> onClick;
    //where is it in the vector
    int myIndex=0;

    MenuButton(int myIndexT, const sf::Vector2f& posT,const sf::Vector2f& sizeT,const std::function<void()>& onClick);

    //sets the position and syncs the shape
    void setPosition(const sf::Vector2f& posT);
};

class BaseMenu{
    public:
    int menuPos=0;
    std::vector<MenuButton> buttons;

    //adds a new button, called in menu manager
    void addButton(const sf::Vector2f& posT,const sf::Vector2f& sizeT,const std::function<void()>& onClickT);
};

class MenuManager{
    public:
    GameplayManager& gameplayManager;
    GameState& gameState;

    BaseMenu mainMenu;
    BaseMenu skinMenu;
    BaseMenu levelMenu;
    BaseMenu settingsMenu;
    BaseMenu pauseMenu;

    MenuManager(GameplayManager& gameplayManagerT,GameState& gameStateT);

    void setGameState(GameState stateT);

    void createMainMenu();
    void createSkinMenu();
    void createLevelMenu();
    void createSettingsMenu();
    void createPausesMenu();
};