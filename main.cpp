#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <vector>
#include <cmath>
#include <fstream>
#include <sstream>
//cośtam
#include "gameData.h"
#include "collision.h"
#include "objects.h"

void setup(MainGameElements& gameElements, GameData& gameData){
    if (!gameElements.font.loadFromFile("assets/textures/arial.TTF")) {
        gameElements.window.close();
    }

    gameElements.window.setFramerateLimit(gameElements.framerate);
}

//whyuqhuyaghfhushf9iudshao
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
    if(checkCollision(gameData.gameplayManager.playerManager.hitbox,gameData.obj[0]->hitbox)){
        gameData.obj[0]->hitbox.setFillColor(sf::Color::Red);
    }
    else{
        gameData.obj[0]->hitbox.setFillColor(sf::Color::White);
    }

    //THIS IS TEMPORARY
    gameData.gameplayManager.playerManager.update(dt,gameData.obj);

}

void render(MainGameElements& gameElements, GameData& gameData){
    gameElements.window.clear(sf::Color(50,50,50));

    //THIS IS TEMPORARY
    gameElements.window.draw(gameData.obj[0]->hitbox);
    gameData.gameplayManager.playerManager.drawDebug(gameElements.window);
    //
    gameElements.window.display();
}

int main(){
    MainGameElements gameElements;
    GameData gameData;
    gameData.obj.push_back(std::make_unique<Block>(sf::Vector2f{50,500}, 0, sf::Vector2f{300,30}));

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


/*
    cd "C:\Users\10pio\OneDrive\Dokumenty\Projekty C++\chessGame"
    taskkill /IM Chess.exe /F


*/
