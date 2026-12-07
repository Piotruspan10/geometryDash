//////////////////////////////////////////
//  Visuals
//  -grafika i wyświetlanie wszystkiego
//
//  -posiada klasy game visuals i klasy menu visuals (powinno przechowywać klka podklas jakiś basic menu może)
//////////////////////////////////////////

#include <SFML/Graphics.hpp>
#include <string>
#include <vector>
#include <cmath>
#include <memory>
#include <unordered_map>

#include "../gameplay/gameplayManager.h"
#include "menuManager.h"
#include "../helper/commonValues.h"

#pragma once

//tekstury do gry są tutaj
struct GameTextures {
    std::unordered_map<PlayerType, std::vector<sf::Texture>> playerTextures;

    std::unordered_map<ObjectType, sf::Texture> objectTextures;
};

//ogarnia grafikę gameplayu
class GameVisualManager {
public:
    GameplayManager& gameplayManager;
    GameState& gameState;
    MenuManager& menuManager;
    sf::RenderWindow& window;

    GameTextures textures;
    float texturesRotation=0;

    GameVisualManager(GameplayManager& gameplayManagerT, GameState& gameStateT, MenuManager& menuManagerT, sf::RenderWindow& windowT);
    void LoadTekstury();

    void drawLevelObjects();
    void drawPlayer(float dt, float rotation);
    float liczenieObrotów(float dt, float grawitacjaKości, float mocSkoku);
};

struct MenuTextures {
    sf::Texture coin;
    sf::Texture noCoin;

    sf::Texture background;
    sf::Texture buttonBox;
    sf::Texture buttonBoxHighlight;

    sf::Texture playButton;
    sf::Texture skinButton;
    sf::Texture levelButton;
    sf::Texture replayButton;
    sf::Texture settingButton;
};

//ogarnia menu
class MenuVisualManager {
public:
    GameplayManager& gameplayManager;
    MenuManager& menuManager;
    GameState& gameState;
    sf::RenderWindow& window;

    GameTextures& gameTextures;
    MenuTextures textures;
    sf::Font font;

    MenuVisualManager(GameTextures& gameTexturesT,GameplayManager& gameplayManagerT,MenuManager& menuManagerT, sf::RenderWindow& windowT, GameState& gameStateT);

    void LoadTekstury();

    float backgroundOffset = 0.f;
    void drawBackground(float dt, float speed);
    void resetBackground();

    void drawMenus();

    void drawSettingsMenu(BaseMenu& menu);
    void drawMainMenu(BaseMenu& menu);
    void drawSkinMenu(BaseMenu& menu);
    void drawLevelMenu(BaseMenu& menu);
    void drawPauseMenu(BaseMenu& menu);

    void drawButtonBox(sf::RectangleShape button, bool highlight, const sf::Color& color);
};

//skleja oba visual managery w kupę
class VisualManager {
public:
    GameplayManager& gameplayManager;
    GameState& gameState;
    MenuManager& menuManager;

    sf::RenderWindow& window;

    GameVisualManager gameVisualManager;
    MenuVisualManager menuVisualManager;

    VisualManager(GameplayManager& gameplayManagerT, GameState& gameStateT, MenuManager& menuManagerT, sf::RenderWindow& windowT);
};
