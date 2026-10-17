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
    gameData.gameplayManager.levelManager.createColumn(0);
}


void processInput(MainGameElements& gameElements, GameData& gameData){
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

    //THIS IS TEMPORARY
    gameData.gameplayManager.playerManager.update(dt,objects);
    gameData.gameplayManager.levelManager.objects[10]->pos.x--;
    gameData.gameplayManager.levelManager.objects[10]->hitbox.setPosition(gameData.gameplayManager.levelManager.objects[10]->pos);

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
    gameData.gameplayManager.levelManager.objects.push_back(std::make_unique<Block>(sf::Vector2f{50,500}, 0, sf::Vector2f{300,30}));

    setup(gameElements, gameData);

    sf::Clock clock;

    while (gameElements.window.isOpen()){
        float dt = clock.restart().asSeconds();

        processInput(gameElements, gameData);

        update(gameElements, gameData,dt);

        render(gameElements, gameData);
    }
    
    return 0;
}