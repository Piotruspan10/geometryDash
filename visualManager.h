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

#include "gameplayManager.h"
#include "menuManager.h"
#include "commonValues.h"

#pragma once

//tekstury do gry są tutaj
struct GameTextures {
    std::unordered_map<PlayerType,int> playerTexturesIndex;
    std::unordered_map<PlayerType, std::vector<sf::Texture>> playerTextures;
    sf::Texture sPortal;
    sf::Texture cPortal;
    sf::Texture blokS;
    sf::Texture kolecS;
    sf::Texture malyKolecS;
    sf::Texture floorKolecS;
};

//ogarnia grafikę gameplayu
class GameVisualManager {
public:
    GameplayManager& gameplayManager;
    GameState& gameState;
    sf::RenderWindow& window;

    GameTextures textures;
    float texturesRotation=0;

    GameVisualManager(GameplayManager& gameplayManagerT, GameState& gameStateT, sf::RenderWindow& windowT);
    void LoadTekstury();

    void drawLevelObjects();
    void drawPlayer(float dt, float rotation);
    float liczenieObrotów(float dt, float grawitacjaKości, float mocSkoku);
};

//ogarnia menu
class MenuVisualManager {
public:
    MenuManager& menuManager;
    sf::RenderWindow& window;
    MenuVisualManager(MenuManager& menuManagerT, sf::RenderWindow& windowT);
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
