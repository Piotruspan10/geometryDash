#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <vector>
#include <cmath>
#include <fstream>
#include <sstream>
#include "gameData.h"
#include "collision.h"
#include "objects.h"

void setup(MainGameElements& gameElements, GameData& gameData){
    if (!gameElements.font.loadFromFile("assets/textures/arial.TTF")) {
        gameElements.window.close();
    }

    gameElements.window.setFramerateLimit(gameElements.framerate);
    gameData.gameplayManager.levelManager.readLevel("assets/poziom.txt");
    gameData.gameplayManager.levelManager.createPierwszyEkran();
    gameData.gameplayManager.levelManager.levelProgress=gameData.gameplayManager.levelManager.pojawionaKolumna*gameData.gameplayManager.levelManager.tileSize.x;

    gameData.gameplayManager.playerManager.setPlayerMode(PlayerType::ship);
}


void processInput(MainGameElements& gameElements, GameData& gameData, float dt){
    sf::Event event;

    while (gameElements.window.pollEvent(event)) {
        if(event.type == sf::Event::Closed)
            gameElements.window.close();
        
        if(gameData.gameState==GameState::gameplay){
            if(event.type == sf::Event::KeyPressed){
                if(event.key.code == sf::Keyboard::Space){
                    //THIS IS TEMPORARY
                    gameData.gameplayManager.playerManager.jump();
                }
            }
        }
        else if(gameData.gameState==GameState::mainMenu){
            if(event.type == sf::Event::KeyPressed){
                if(event.key.code == sf::Keyboard::W){
                    
                }
                else if(event.key.code == sf::Keyboard::S){

                }
            }
        }
    }

    gameData.gameplayManager.playerManager.isJumpHeldDown=sf::Keyboard::isKeyPressed(sf::Keyboard::Space);
    gameData.gameplayManager.playerManager.onHoldJump(dt);
}

void update(MainGameElements& gameElements, GameData& gameData, float dt){
    auto& objects = gameData.gameplayManager.levelManager.objects;
    for(auto& object : objects){
        if(checkCollision(gameData.gameplayManager.playerManager.hitbox,object->hitbox)){
            object->hitbox.setFillColor(sf::Color::Red);
        }
        else{
            object->hitbox.setFillColor(sf::Color::White);
        }
    }

<<<<<<< HEAD
    //THIS IS TEMPORARY
    gameData.gameplayManager.levelManager.levelProgress+=gameData.gameplayManager.levelManager.levelSpit*dt;
    gameData.gameplayManager.playerManager.update(dt,objects);
    gameData.gameplayManager.levelManager.przesunWszstkoWLewo(dt);
    gameData.gameplayManager.levelManager.createReszteLevela();
=======
    gameData.gameplayManager.update(dt);
>>>>>>> 2b68ff101d892d0145f244712efb9779c56142b7

}

void render(MainGameElements& gameElements, GameData& gameData){
    gameElements.window.clear(sf::Color(50,50,50));

    //THIS IS TEMPORARY
    gameData.visualManager.gameVisualManager.drawLevelObjects();
    gameData.visualManager.gameVisualManager.drawPlayer();
    //
    gameElements.window.display();
}

int main(){
    MainGameElements gameElements;
    GameData gameData{gameElements.window};
    

    setup(gameElements, gameData);

    sf::Clock clock;

    while (gameElements.window.isOpen()){
        float dt = clock.restart().asSeconds();
        if(dt>0.16) dt=0;

        processInput(gameElements, gameData, dt);

        update(gameElements, gameData,dt);

        render(gameElements, gameData);
    }
    
    return 0;
}