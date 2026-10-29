#include <SFML/Graphics.hpp>
#include <string>
#include <vector>
#include <cmath>
#include <functional>
#include <unordered_map>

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

enum class MenuAction{
    up,
    down,
    left,
    right,
    click,
    exit
};

class MenuManager{
    public:
    GameplayManager& gameplayManager;
    GameState& gameState;

    std::unordered_map<GameState, BaseMenu> menus;

    MenuManager(GameplayManager& gameplayManagerT,GameState& gameStateT);

    void setGameState(GameState stateT);

    void menuMoveAction(MenuAction action);
    void menuEscapeAction();
    void doMenuAction(MenuAction action);

    void createMainMenu();
    void createSkinMenu();
    void createLevelMenu();
    void createSettingsMenu();
    void createPausesMenu();
};