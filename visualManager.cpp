#include <SFML/Graphics.hpp>
#include <string>
#include <vector>
#include <cmath>

#include "visualManager.h"
#include "gameplayManager.h"
#include "menuManager.h"
#include "commonValues.h"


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

    if(textures.sPortal.loadFromFile("assets/textures/balon.png")==false){
        window.close();
    }
    if(textures.cPortal.loadFromFile("assets/textures/atak.png")==false){
        window.close();
    }
    if(textures.blokS.loadFromFile("assets/textures/blok.png")==false){
        window.close();
    }
    if(textures.kolecS.loadFromFile("assets/textures/kolec.png")==false){
        window.close();
    }
    if(textures.malyKolecS.loadFromFile("assets/textures/malyKolec.png")==false){
        window.close();
    }
}


GameVisualManager::GameVisualManager(GameplayManager& gameplayManagerT, GameState& gameStateT, sf::RenderWindow& windowT)
        : gameplayManager(gameplayManagerT),
            gameState(gameStateT),
            window(windowT) {
}

void GameVisualManager::drawLevelObjects(){// napraw malyKolec i zrób resztę bloków (czy ty(@PiotrusPan10) nie zjebałeś małych kolców?)
   for(auto& o : gameplayManager.levelManager.objects){
        if(o->type==ObjectType::block){

            sf::Sprite blok;

            blok.setTexture(textures.blokS);
            const sf::FloatRect obwódBloku = o->hitbox.getGlobalBounds();
            blok.setScale(
                obwódBloku.width / static_cast<float>(textures.blokS.getSize().x),
                obwódBloku.height / static_cast<float>(textures.blokS.getSize().y)
            );
            blok.setOrigin(
                textures.blokS.getSize().x / 2.f,
                textures.blokS.getSize().y / 2.f
            );
            blok.setPosition(o->hitbox.getPosition());
            window.draw(blok);
        } 
        else if(o->type==ObjectType::portalShip){

            sf::Sprite portalStatku;

            portalStatku.setTexture(textures.sPortal);
            const sf::FloatRect obwódBloku = o->hitbox.getGlobalBounds();
            portalStatku.setScale(
                obwódBloku.width / static_cast<float>(textures.sPortal.getSize().x),
                obwódBloku.height / static_cast<float>(textures.sPortal.getSize().y)
            );
            portalStatku.setOrigin(
                textures.cPortal.getSize().x / 2.f,
                textures.cPortal.getSize().y / 2.f
            );
            portalStatku.setPosition(o->hitbox.getPosition());
            window.draw(portalStatku);
        } 
        else if(o->type==ObjectType::portalCube){

            sf::Sprite portalKiuba;

            portalKiuba.setTexture(textures.cPortal);
            const sf::FloatRect obwódBloku = o->hitbox.getGlobalBounds();
            portalKiuba.setScale(
                obwódBloku.width / static_cast<float>(textures.cPortal.getSize().x),
                obwódBloku.height / static_cast<float>(textures.cPortal.getSize().y)
            );
            portalKiuba.setOrigin(
                textures.sPortal.getSize().x / 2.f,
                textures.sPortal.getSize().y / 2.f
            );
            portalKiuba.setPosition(o->hitbox.getPosition());
            window.draw(portalKiuba);
        } 
        else if(o->type==ObjectType::spike){

            sf::Sprite kolec;

            kolec.setTexture(textures.kolecS);
            const sf::FloatRect obwódBloku = o->hitbox.getGlobalBounds();
            kolec.setScale(
                obwódBloku.width / static_cast<float>(textures.kolecS.getSize().x),
                obwódBloku.height / static_cast<float>(textures.kolecS.getSize().y)
            );
            kolec.setOrigin(
                textures.kolecS.getSize().x / 2.f,
                textures.kolecS.getSize().y / 2.f
            );
            kolec.setPosition(o->hitbox.getPosition());
            window.draw(kolec);
        } 
        else if(o->type==ObjectType::shortSpike){

            sf::Sprite malyKolec;

            malyKolec.setTexture(textures.malyKolecS);
            const sf::FloatRect obwódBloku = o->hitbox.getGlobalBounds();
            malyKolec.setScale(
                obwódBloku.width / static_cast<float>(textures.malyKolecS.getSize().x),
                obwódBloku.height / static_cast<float>(textures.malyKolecS.getSize().y)
            );
            malyKolec.setOrigin(
                textures.malyKolecS.getSize().x / 2.f,
                textures.malyKolecS.getSize().y / 2.f
            );
            malyKolec.setPosition(o->hitbox.getPosition());
            window.draw(malyKolec);
        } 
        else window.draw(o->hitbox);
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
