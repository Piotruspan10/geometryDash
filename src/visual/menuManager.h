#include <SFML/Graphics.hpp>
#include <string>
#include <vector>
#include <cmath>
#include <functional>
#include <unordered_map>

#include "../gameplay/gameplayManager.h"
#include "../helper/commonValues.h"

#pragma once


struct Skiny{
    int numerSkina;
    std::string nazwaTrybu;
};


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

    int musicVolume = 50;
    bool areYouSure=false;

    //all the actual menus
    std::unordered_map<GameState, BaseMenu> menus;

    std::unordered_map<PlayerType,int> playerTexturesIndex;
    std::unordered_map<PlayerType,int> playerTexturesAmount;

    MenuManager(GameplayManager& gameplayManagerT,GameState& gameStateT);

    //safely set the gamestate
    void setGameState(GameState stateT);

    void updateSettings();

    //actions like up,down,left,right
    void menuMoveAction(MenuAction action);
    //clicking the "escape" key on keyboard
    void menuEscapeAction();
    //menu actions
    void doMenuAction(MenuAction action);

    void updateSkinMenu();

    void createMainMenu();
    void createSkinMenu();
    void createLevelMenu();
    void createSettingsMenu();
    void createPausesMenu();
};