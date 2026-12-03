#include <SFML/Graphics.hpp>
#include <string>
#include <vector>
#include <cmath>
#include <algorithm>
#include <iostream>

#include "gameplayManager.h"
#include "playerManager.h"
#include "levelManager.h"
#include "../sound/musicManager.h"
#include "../helper/collision.h"

GameplayManager::GameplayManager(GameState& gamestateT,sf::RenderWindow& windowT,MusicManager& musicManagerT) :
    levelManager(windowT),
    musicManager(musicManagerT),
    gamestate(gamestateT){

}

void GameplayManager::updateCameraY(){
    sf::View view = levelManager.window.getView();
    const sf::Vector2f viewSize = view.getSize();
    const float halfViewHeight = viewSize.y / 2.f;
    const float boundary = std::min(cameraBoundry, halfViewHeight);
    const float viewTop = view.getCenter().y - halfViewHeight;
    const float viewBottom = view.getCenter().y + halfViewHeight;
    float cameraY = view.getCenter().y;

    //Keep the camera still until the player reaches the vertical dead-zone edge.
    if(playerManager.pos.y < viewTop + boundary){
        cameraY = playerManager.pos.y + halfViewHeight - boundary;
    }
    else if(playerManager.pos.y > viewBottom - boundary){
        cameraY = playerManager.pos.y - halfViewHeight + boundary;
    }

    //Clamp the view to the level, or center it if the level is shorter than the view.
    const float minCameraY = levelManager.levelTop + halfViewHeight;
    const float maxCameraY = levelManager.levelBottom - halfViewHeight;
    if(levelManager.levelBottom - levelManager.levelTop <= viewSize.y){
        cameraY = (levelManager.levelTop + levelManager.levelBottom) / 2.f;
    }
    else if(cameraY < minCameraY){
        cameraY = minCameraY;
    }
    else if(cameraY > maxCameraY){
        cameraY = maxCameraY;
    }

    view.setCenter(view.getCenter().x, cameraY);
    levelManager.window.setView(view);
}

void GameplayManager::checkInteractibleObjects(){
    playerManager.canJumpFromOrb=false;

    for(auto& o : levelManager.objects){
        if(o->interactible==false) continue;

        if(!checkCollision(o->hitbox,playerManager.hitbox)) continue;

        if(playerManager.type!=PlayerType::cube && o->type==ObjectType::portalCube){
            playerManager.setPlayerMode(PlayerType::cube);
        }
        else if(playerManager.type!=PlayerType::ship && o->type==ObjectType::portalShip){
            playerManager.setPlayerMode(PlayerType::ship);
        }
        else if(o->type==ObjectType::jumpPadYellow){
            playerManager.speedY= -1500;
            playerManager.jumpBufferTimer=0;
            playerManager.coyoteTimer=0;
        }
        else if(o->type==ObjectType::orbYellow){
            playerManager.canJumpFromOrb=true;
        }
        else if(o->type==ObjectType::coin){
            auto& coin = static_cast<Coin&>(*o);

            if (coin.znaleziona==false) {
                coin.znaleziona = true;
                if(levelManager.vMonety.size()>coin.któraMoneta){
                    levelManager.vMonety[coin.któraMoneta]=true;
                }
            }
        }
    }
}

void GameplayManager::update(float dt){
    if(gamestate != GameState::gameplay) return;

    if(!playerManager.alive){
        levelManager.zapiszStatyLevela();
        playerManager.reset();
        levelManager.resetLevel();
        musicManager.backgroundMusic.stop();
        musicManager.backgroundMusic.play();
    }

    if(!levelManager.levelEnded){
        levelManager.updateLevel(dt);
        checkInteractibleObjects();
        playerManager.update(dt, levelManager.objects);
        updateCameraY();
    }
    else{
        levelManager.zapiszStatyLevela();
        gamestate = GameState::levelSelect;
        playerManager.reset();
        levelManager.resetLevel();
        levelManager.window.setView(makeLogicalView(levelManager.window.getSize()));

        musicManager.backgroundMusic.stop();
        musicManager.startBackgroundMusic("assets/sounds/menuScreen.mp3",musicManager.musicVolume);
    }
}

void GameplayManager::startLevel(int index){
    levelManager.readLevel(levelManager.levelFiles[index].first);
    levelManager.resetLevel();
    gamestate=GameState::gameplay;
}