#include <SFML/Graphics.hpp>
#include <string>
#include <vector>
#include <cmath>

#include "visualManager.h"
#include "gameplayManager.h"
#include "menuManager.h"
#include "commonValues.h"

#include <iostream>


float GameVisualManager::liczenieObrotów(float dt, float grawitacjaKości, float mocSkoku){
    float ilośćKlatek=(mocSkoku/(dt*grawitacjaKości))+((mocSkoku-(dt*grawitacjaKości))/(dt*grawitacjaKości));
    float ilośćObrotów=180/ilośćKlatek;
    return ilośćObrotów;
}


void GameVisualManager::LoadTekstury(){
    for(int i=0;i<2;i++){
        textures.playerTexturesIndex[PlayerType(i)]=0;
    }

    sf::Texture temp;
    //cube
    for(const auto& f : findFiles("assets/textures/player/cube",".png")){
        if(temp.loadFromFile(f.string())==false){
            window.close();
        }
        textures.playerTextures[PlayerType::cube].push_back(temp);
    }
    //ship
    for(const auto& f : findFiles("assets/textures/player/ship",".png")){
        if(temp.loadFromFile(f.string())==false){
            window.close();
        }
        textures.playerTextures[PlayerType::ship].push_back(temp);
    }
}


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
void GameVisualManager::drawPlayer(float dt, float rotation){
    sf::Sprite playerSprite;
    const auto& player = gameplayManager.playerManager;
    sf::Texture* playerTexture = nullptr;

    auto setCorrectTexture = [this, &playerTexture](PlayerType type){
        if(textures.playerTextures[type].size()>textures.playerTexturesIndex[type]){
            playerTexture = &textures.playerTextures[type][textures.playerTexturesIndex[type]];
        }
    };

    if(player.type == PlayerType::ship){
        setCorrectTexture(PlayerType::ship);
    }
    else if(player.type == PlayerType::cube){
        setCorrectTexture(PlayerType::cube);
    }
    else {
        return;
    }

    if(playerTexture == nullptr){
        return;
    }

    playerSprite.setTexture(*playerTexture);
    playerSprite.setScale(
        player.size.x / static_cast<float>(playerTexture->getSize().x),
        player.size.y / static_cast<float>(playerTexture->getSize().y)
    );

    playerSprite.setOrigin(sf::Vector2f{
        playerSprite.getLocalBounds().width / 2.f,
        playerSprite.getLocalBounds().height / 2.f
    });
    playerSprite.setPosition(player.pos);

    if(player.grounded==false && player.type==PlayerType::cube){
        texturesRotation+=liczenieObrotów(dt, player.cubeGravity , player.cubeJumpPower);
        if(texturesRotation>=360) texturesRotation-=360;
        playerSprite.rotate(texturesRotation);
    }
    else if(player.grounded==true && player.type==PlayerType::cube){
        if(texturesRotation>=360) texturesRotation-=360;
        if(texturesRotation<45 && texturesRotation>=0 || texturesRotation>=305 && texturesRotation<360) texturesRotation=0;
        else if(texturesRotation<135 && texturesRotation>=45) texturesRotation=90;
        else if(texturesRotation>=135 && texturesRotation<225) texturesRotation=180;
        else if(texturesRotation>=225 && texturesRotation<305) texturesRotation=270;
        std::cout << texturesRotation <<"\n";
        playerSprite.setRotation(texturesRotation);
    }

    window.draw(playerSprite);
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
