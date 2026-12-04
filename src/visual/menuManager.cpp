#include <SFML/Graphics.hpp>
#include <string>
#include <vector>
#include <cmath>
#include <functional>
#include <fstream>
#include "../gameplay/nlohmann/json.hpp"
#include <iostream>

#include "../gameplay/gameplayManager.h"
#include "../helper/commonValues.h"
#include "menuManager.h"
#include "../helper/commonValues.h"

MenuButton::MenuButton(int myIndexT, const sf::Vector2f& posT, const sf::Vector2f& sizeT, const std::function<void()>& onClickT)
        : pos(posT),
            onClick(onClickT),
            myIndex(myIndexT) {

    shape.setSize(sizeT);
    shape.setPosition(posT);
    shape.setOrigin(shape.getSize()/2.f);
}

void MenuButton::setPosition(const sf::Vector2f& posT) {
    pos = posT;
    shape.setPosition(pos);
}

void BaseMenu::addButton(const sf::Vector2f& posT, const sf::Vector2f& sizeT, const std::function<void()>& onClickT) {
    buttons.emplace_back(static_cast<int>(buttons.size()), posT, sizeT, onClickT);
}

MenuManager::MenuManager(GameplayManager& gameplayManagerT,GameState& gameStateT)
        : gameplayManager(gameplayManagerT),
            gameState(gameStateT),
            musicVolume(gameplayManagerT.musicManager.musicVolume),
            menus{
                {GameState::mainMenu, {}},
                {GameState::skinMenu, {}},
                {GameState::levelSelect, {}},
                {GameState::settings, {}},
                {GameState::paused, {}}
            } {

}

void MenuManager::setGameState(GameState stateT){
    switch (stateT)
    {
    case GameState::mainMenu:
        gameState=GameState::mainMenu;
        break;
    case GameState::levelSelect:
        gameState=GameState::levelSelect;
        gameplayManager.levelManager.wczytajStatyLevela();
        createLevelMenu();
        break;
    case GameState::settings:
        gameState=GameState::settings;
        areYouSure=false;
        break;
    case GameState::gameplay:
        gameState=GameState::gameplay;
        break;
    case GameState::skinMenu:
        gameState=GameState::skinMenu;
        createSkinMenu();
        break;
    default:
        gameState=stateT;
        break;
    }
}

void MenuManager::menuMoveAction(MenuAction action){
    //ta funkcja jest zajebista i nie waż się jej dotykać (do Samiego)

    int xMul=0, yMul=0, sideMul=0;
    switch(action){
        case MenuAction::down:
        xMul=0;
        yMul=1;
        sideMul=1;
        break;
        case MenuAction::up:
        xMul=0;
        yMul=-1;
        sideMul=1;
        break;
        case MenuAction::right:
        xMul=1;
        yMul=0;
        sideMul=-1;
        break;
        case MenuAction::left:
        xMul=-1;
        yMul=0;
        sideMul=-1;
        break;
    }

    BaseMenu& menu = menus.at(gameState);
    const sf::Vector2f anchorButtonPos = menu.buttons[menu.menuPos].pos;

    float minDis=-1;
    int selectedButtonIdx=-1;

    for(int i=0;i<menu.buttons.size();i++){
        if(i==menu.menuPos) continue;

        //get vector relative to anchor
        sf::Vector2f bPos=menu.buttons[i].pos-anchorButtonPos;

        //if it is in the correct quarter of the screen
        if(bPos.x*xMul>=0 && bPos.y*yMul>=0 && abs(bPos.x)*sideMul<=abs(bPos.y)*sideMul){
            float dis=bPos.x*bPos.x + bPos.y*bPos.y;

            if(minDis == -1 || dis<minDis){
                minDis=dis;
                selectedButtonIdx=i;
            }
        }
    }

    if(selectedButtonIdx==-1 || minDis==-1) return;

    menu.menuPos=selectedButtonIdx;

    if(gameState==GameState::skinMenu){
        updateSkinMenu();
    }
}

void MenuManager::updateSettings(){

    std::ifstream ZapisTxt("assets/levels/zapisy/zapisSkinow.json");
    nlohmann::json zapisgrafiki;
    std::vector<Skiny> skin;
    skin.resize(int(PlayerType::size));
    if (ZapisTxt.peek() != std::ifstream::traits_type::eof()) {
        ZapisTxt >> zapisgrafiki;
        if(zapisgrafiki.contains("Save")&&
        zapisgrafiki["Save"].contains("Skiny")){
            for(int i=0;i<int(PlayerType::size);i++){
                PlayerType typ = PlayerType(i);
                const std::string typeName = (typ == PlayerType::cube) ? "cube" : "ship";
                if(zapisgrafiki["Save"]["Skiny"].contains(typeName)) skin[i].numerSkina = zapisgrafiki["Save"]["Skiny"][typeName], skin[i].nazwaTrybu = typeName;
            }
        }
    }

    nlohmann::json zapisUstawień;

    zapisUstawień["Save"]["Ustawienia"] = nlohmann::json::object();
    zapisUstawień["Save"]["Ustawienia"]["dzwięk"] = musicVolume;
    zapisUstawień["Save"]["Ustawienia"]["debugMode"] = CONST::debugMode;
    for(int i=0; i<int(PlayerType::size); i++) zapisUstawień["Save"]["Skiny"][skin[i].nazwaTrybu] = skin[i].numerSkina;

    


    std::ofstream LevelJson("assets/levels/zapisy/zapisSkinow.json");
    if (LevelJson.is_open()) {
                LevelJson << zapisUstawień.dump(4);
                LevelJson.close();
    }
}


void MenuManager::menuEscapeAction(){
    //w przypdaku mainMEnu wychodzi z gry w main.cpp
    switch (gameState)
    {
    case GameState::settings:
        setGameState(GameState::mainMenu);
        updateSettings();
        areYouSure=false;
        break;
    case GameState::skinMenu:
        setGameState(GameState::mainMenu);
        break;
    case GameState::levelSelect:
        setGameState(GameState::mainMenu);
        gameplayManager.levelManager.window.setView(gameplayManager.levelManager.window.getDefaultView());
        break;
    case GameState::gameplay:
        setGameState(GameState::paused);
        gameplayManager.musicManager.pauseBackgroundMusic();
        break;
    case GameState::paused:
        setGameState(GameState::gameplay);
        gameplayManager.musicManager.backgroundMusic.play();
        break;
    }
}

void MenuManager::doMenuAction(MenuAction action){
    //always allow triying to escape
    if(action==MenuAction::exit){
        menuEscapeAction();
    }

    //czy istniejie takie menu
    const auto menuIt = menus.find(gameState);
    if (menuIt == menus.end()) {
        return;
    }

    //czy pozycja w menu jest okej
    BaseMenu& menu = menuIt->second;
    if (menu.buttons.empty() ||
        menu.menuPos < 0 ||
        menu.menuPos >= static_cast<int>(menu.buttons.size())) {
        return; // No valid button is selected.
    }

    switch (action){
        case MenuAction::click:
            //upewnić się czy istniejie funkcja
            if (menu.buttons[menu.menuPos].onClick) {
                if(gameState == GameState::levelSelect){
                    gameplayManager.musicManager.playSound("enter", musicVolume);
                }
                else{
                    gameplayManager.musicManager.playSound("click", musicVolume);
                }
                menu.buttons[menu.menuPos].onClick();
            }
            break;
        case MenuAction::up:
        case MenuAction::down:
        case MenuAction::left:
        case MenuAction::right:
            menuMoveAction(action);
            break;
    }
}

void MenuManager::updateSkinMenu(){
    BaseMenu& menu = menus.at(GameState::skinMenu);
    const float horizontalSpacing = 150.f;
    const float verticalSpacing = 200.f;
    int startIdx = 0;
    int selectedRow = -1;

    for(int i=0;i<int(PlayerType::size);i++){
        const int rowCount = playerTexturesAmount[PlayerType(i)];
        if(menu.menuPos >= startIdx && menu.menuPos < startIdx + rowCount){
            selectedRow = i;
            break;
        }
        startIdx += rowCount;
    }

    if(selectedRow == -1){
        return;
    }

    const PlayerType selectedType = PlayerType(selectedRow);
    const int rowCount = playerTexturesAmount[selectedType];
    if(startIdx + rowCount > static_cast<int>(menu.buttons.size())){
        return;
    }

    const int selectedSkin = menu.menuPos - startIdx;
    for(int i=0;i<rowCount;i++){
        menu.buttons[i+startIdx].setPosition(sf::Vector2f{(CONST::windowSizeX/2)+(horizontalSpacing*(i-selectedSkin)),(CONST::windowSizeY/2)+verticalSpacing*selectedRow});
    }

    #pragma region zapis skinów

    std::ifstream ZapisTxt("assets/levels/zapisy/zapisSkinow.json");
    nlohmann::json zapisUstawień;
    int głośność;
    bool debug;
    if (ZapisTxt.peek() != std::ifstream::traits_type::eof()) {
        ZapisTxt >> zapisUstawień;
        if(zapisUstawień.contains("Save")&&
        zapisUstawień["Save"].contains("Ustawienia")){
            if(zapisUstawień["Save"]["Ustawienia"].contains("dzwięk")) głośność = zapisUstawień["Save"]["Ustawienia"]["dzwięk"];
            if(zapisUstawień["Save"]["Ustawienia"].contains("debugMode")) debug = zapisUstawień["Save"]["Ustawienia"]["debugMode"];
        }
        
    }

    nlohmann::json zapisSkinow;
    
    zapisSkinow["Save"]["Skiny"] = nlohmann::json::object();
    for(int i=0;i<int(PlayerType::size);i++){
        PlayerType type = PlayerType(i);
        const std::string typeName = (type == PlayerType::cube) ? "cube" : "ship";
        zapisSkinow["Save"]["Skiny"][typeName] = playerTexturesIndex[type];
    }
    zapisSkinow["Save"]["Ustawienia"]["dzwięk"] = głośność; 
    zapisSkinow["Save"]["Ustawienia"]["debugMode"] = debug; 
    std::ofstream LevelJson("assets/levels/zapisy/zapisSkinow.json");
    if (LevelJson.is_open()) {
                LevelJson << zapisSkinow.dump(4);
                LevelJson.close();
    }

    
    #pragma endregion

}

#pragma region menuCreation

void MenuManager::createMainMenu() {
    BaseMenu& menu = menus.at(GameState::mainMenu);
    menu.buttons.clear();
    menu.addButton({640,360},{200,200}, [this]() {
        setGameState(GameState::levelSelect);
    });
    menu.addButton({340,360},{100,100}, [this]() {
        setGameState(GameState::skinMenu);
    });
    menu.addButton({940,360},{100,100}, [this]() {
        setGameState(GameState::settings);
    });
}

void MenuManager::createSkinMenu() {

    nlohmann::json zapisSkinow;
    std::ifstream ZapisTxt("assets/levels/zapisy/zapisSkinow.json");

    if (ZapisTxt.peek() != std::ifstream::traits_type::eof()) {
        ZapisTxt >> zapisSkinow;

        for (int i = 0; i < int(PlayerType::size); ++i) {
            PlayerType typ = PlayerType(i);
            std::string typeName = (typ == PlayerType::cube) ? "cube" : "ship";

            if (zapisSkinow.contains("Save") &&
                zapisSkinow["Save"].contains("Skiny") &&
                zapisSkinow["Save"]["Skiny"].contains(typeName) &&
                zapisSkinow["Save"]["Skiny"][typeName].is_number_integer()) {
                int index = zapisSkinow["Save"]["Skiny"][typeName].get<int>();
                if (index >= 0 && index < playerTexturesAmount[typ]) {
                    playerTexturesIndex[typ] = index;
                }
            }
        }
    }

    BaseMenu& menu = menus.at(GameState::skinMenu);
    menu.buttons.clear();
    const float horizontalSpacing = 150.f;
    const float verticalSpacing = 200.f;
    PlayerType tempType;

    for(int i=0;i<int(PlayerType::size);i++){
        tempType=PlayerType(i);
        for(int j=0;j<playerTexturesAmount[tempType];j++){
            menu.addButton(sf::Vector2f{(CONST::windowSizeX/2)+(horizontalSpacing*(j-playerTexturesIndex[tempType])),(CONST::windowSizeY/2)+verticalSpacing*i},{128,128},[this, tempType, j]() {
                playerTexturesIndex[tempType] = j;
                updateSkinMenu();
            });
        }
    }
}

void MenuManager::createLevelMenu() {
    BaseMenu& menu = menus.at(GameState::levelSelect);
    menu.buttons.clear();
    for(int i=0;i<gameplayManager.levelManager.levelFiles.size();i++){
        menu.addButton({640,float(100+150*i)},{680,100}, [this, i]() {
            gameplayManager.startLevel(i);
            gameplayManager.musicManager.backgroundMusic.stop();
            if(gameplayManager.levelManager.levelFiles[i].second == "1"){
                gameplayManager.musicManager.startBackgroundMusic("assets/sounds/StereoMadness.mp3",gameplayManager.musicManager.musicVolume);
            }
            else{
                gameplayManager.musicManager.startBackgroundMusic("assets/sounds/practiceMusic.mp3",gameplayManager.musicManager.musicVolume);
            }
            gameplayManager.levelManager.window.setView(gameplayManager.levelManager.window.getDefaultView());
        });
    }
}

void MenuManager::createSettingsMenu() {

    nlohmann::json zapisUstawień;
    std::ifstream ZapisTxt("assets/levels/zapisy/zapisSkinow.json");

    if (ZapisTxt.peek() != std::ifstream::traits_type::eof()) {
        ZapisTxt >> zapisUstawień;

        if (zapisUstawień.contains("Save") &&
            zapisUstawień["Save"].contains("Ustawienia") &&
            zapisUstawień["Save"]["Ustawienia"].contains("dzwięk") &&
            zapisUstawień["Save"]["Ustawienia"]["dzwięk"].is_number_integer()) {
            int głośność = zapisUstawień["Save"]["Ustawienia"]["dzwięk"].get<int>();
            if (głośność >= 0 && głośność <= 100) {
                musicVolume = głośność;
            }
        }
        if (zapisUstawień.contains("Save") &&
            zapisUstawień["Save"].contains("Ustawienia") &&
            zapisUstawień["Save"]["Ustawienia"].contains("debugMode") &&
            zapisUstawień["Save"]["Ustawienia"]["debugMode"].is_boolean()) {
            bool debug = zapisUstawień["Save"]["Ustawienia"]["debugMode"].get<bool>();
            CONST::debugMode = debug;
        }
    
    }

    BaseMenu& menu = menus.at(GameState::settings);
    menu.buttons.clear();

    for(int i=0;i<11;i++){
        menu.addButton(sf::Vector2f(CONST::windowSizeX/2.f + 50*i - 136,CONST::windowSizeY/2.f - 180.f),sf::Vector2f(48,48),[this, i]() {
            musicVolume = 10 * i;
            gameplayManager.musicManager.backgroundMusic.setVolume(musicVolume);
        });
    }
    menu.addButton(sf::Vector2f(CONST::windowSizeX/2.f+20.f,CONST::windowSizeY/2.f),sf::Vector2f(128,64),[this]() {
        CONST::debugMode=!CONST::debugMode;
    });
    menu.addButton(sf::Vector2f(CONST::windowSizeX/2.f+200.f,CONST::windowSizeY/2.f + 180.f),sf::Vector2f(128,64),[this]() {
        if(!areYouSure){
            areYouSure=true;
        }
        else{
            areYouSure=false;
            std::ofstream file("assets/levels/zapisy/statystyki.json", std::ios::trunc);
            file.close();
            gameplayManager.levelManager.wczytajStatyLevela();
        }
    });

    
}

void MenuManager::createPausesMenu() {
    BaseMenu& menu = menus.at(GameState::paused);
    menu.buttons.clear();

    menu.addButton(sf::Vector2f(CONST::windowSizeX/2.f,CONST::windowSizeY/2.f + 150.f),sf::Vector2f(196,196),[this]() {
        setGameState(GameState::gameplay);
        gameplayManager.musicManager.backgroundMusic.play();
    });
    menu.addButton(sf::Vector2f(CONST::windowSizeX/2.f - 300,CONST::windowSizeY/2.f + 150.f),sf::Vector2f(128,128),[this]() {
        gameplayManager.levelManager.zapiszStatyLevela();
        gameplayManager.levelManager.resetLevel();
        gameplayManager.playerManager.reset();
        setGameState(GameState::gameplay);
        gameplayManager.musicManager.backgroundMusic.stop();
        gameplayManager.musicManager.backgroundMusic.play();
    });
    menu.addButton(sf::Vector2f(CONST::windowSizeX/2.f + 300,CONST::windowSizeY/2.f + 150.f),sf::Vector2f(128,128),[this]() {
        gameplayManager.levelManager.zapiszStatyLevela();
        gameplayManager.levelManager.resetLevel();
        gameplayManager.playerManager.reset();
        setGameState(GameState::levelSelect);
        gameplayManager.musicManager.backgroundMusic.stop();
        gameplayManager.musicManager.startBackgroundMusic("assets/sounds/menuScreen.mp3",musicVolume);
    });
}

#pragma endregion