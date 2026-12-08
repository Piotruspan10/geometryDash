#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include "src/gameData.h"
#include "src/helper/collision.h"
#include "src/gameplay/objects.h"

// bugi do naprawy/rzeczy do zrobienia: uwzględnij poziomy bez nazwy!!!!!

void setup(MainGameElements& gameElements, GameData& gameData){
    if (!gameData.visualManager.menuVisualManager.font.loadFromFile("assets/textures/arial.TTF")) {
        gameElements.window.close();
    }

    gameElements.window.setFramerateLimit(gameElements.framerate);
    gameElements.window.setView(makeLogicalView(gameElements.window.getSize()));

    gameData.menuManager.createMainMenu();
    gameData.menuManager.createSkinMenu();
    gameData.menuManager.createSettingsMenu();
    gameData.menuManager.createPausesMenu();


    gameData.visualManager.gameVisualManager.LoadTekstury();
    gameData.visualManager.menuVisualManager.LoadTekstury();

    gameData.gameplayManager.levelManager.wczytajStatyLevela();

    gameData.musicManager.loadSounds();
    gameData.musicManager.startBackgroundMusic("assets/sounds/menuScreen.mp3",gameData.menuManager.musicVolume);

    sf::Image icon;
    icon.loadFromFile("assets/textures/ui/skinButton.png");
    gameElements.window.setIcon(icon.getSize().x,icon.getSize().y,icon.getPixelsPtr());
}


void processInput(MainGameElements& gameElements, GameData& gameData, float dt){
    sf::Event event;

    while (gameElements.window.pollEvent(event)) {
        //constant controls
        if(event.type == sf::Event::Closed)
            gameElements.window.close();
        if(event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::F1){
            CONST::debugMode=!CONST::debugMode;
        }
        if (event.type == sf::Event::Resized &&
            event.size.width > 0 && event.size.height > 0) {
            auto view = gameElements.window.getView();
            view.setSize(CONST::windowSizeX, CONST::windowSizeY);
            view.setViewport(letterboxViewport(event.size.width, event.size.height));
            gameElements.window.setView(view);
        }

        //gameplay controls
        if(gameData.gameState==GameState::gameplay){
            if(event.type == sf::Event::KeyPressed){
                if(event.key.code == sf::Keyboard::Space){
                    gameData.gameplayManager.playerManager.jump();
                }
                else if(event.key.code == sf::Keyboard::Escape){
                    gameData.menuManager.doMenuAction(MenuAction::exit);
                }
                else if(event.key.code == sf::Keyboard::R){
                    gameData.gameplayManager.playerManager.reset();
                    gameData.gameplayManager.levelManager.resetLevel();
                }
            }
            if(event.type == sf::Event::MouseButtonPressed){
                if(event.mouseButton.button == sf::Mouse::Left){
                    gameData.gameplayManager.playerManager.jump();
                }
            }
        }
        // non-gameplay controls
        else if(gameData.gameState!=GameState::gameplay){
            if(event.type == sf::Event::KeyPressed){
                if(event.key.code == sf::Keyboard::W || event.key.code == sf::Keyboard::Up){
                    gameData.menuManager.doMenuAction(MenuAction::up);
                }
                else if(event.key.code == sf::Keyboard::A || event.key.code == sf::Keyboard::Left){
                    gameData.menuManager.doMenuAction(MenuAction::left);
                }
                else if(event.key.code == sf::Keyboard::S || event.key.code == sf::Keyboard::Down){
                    gameData.menuManager.doMenuAction(MenuAction::down);
                }
                else if(event.key.code == sf::Keyboard::D || event.key.code == sf::Keyboard::Right){
                    gameData.menuManager.doMenuAction(MenuAction::right);
                }
                else if(event.key.code == sf::Keyboard::Space || event.key.code == sf::Keyboard::Enter){
                    gameData.menuManager.doMenuAction(MenuAction::click);
                }
                else if(event.key.code == sf::Keyboard::Escape){
                    if (gameData.gameState == GameState::mainMenu) {
                        gameElements.window.close();
                    } else {
                        gameData.menuManager.doMenuAction(MenuAction::exit);
                    }
                }
            }
        }
    }

    gameData.gameplayManager.playerManager.isJumpHeldDown=sf::Keyboard::isKeyPressed(sf::Keyboard::Space) || sf::Mouse::isButtonPressed(sf::Mouse::Left);
    gameData.gameplayManager.playerManager.onHoldJump(dt);
}

void update(MainGameElements& gameElements, GameData& gameData, float dt){
    if(gameData.gameState == GameState::gameplay){
        for(auto& o : gameData.gameplayManager.levelManager.objects){
            if(checkCollision(gameData.gameplayManager.playerManager.hitbox,o->hitbox)){
                o->hitbox.setFillColor(sf::Color::Magenta);
            }
            else{
                if(o->solid){
                    o->hitbox.setFillColor(sf::Color::White);
                }
                else if(o->deadly){
                    o->hitbox.setFillColor(sf::Color::Red);
                }
                else if(o->interactible){
                    o->hitbox.setFillColor(sf::Color::Green);
                }
                else{
                    o->hitbox.setFillColor(sf::Color(100,100,100));
                }
            }
        }
        gameData.gameplayManager.update(dt);
    }
    else if(gameData.gameState == GameState::levelSelect){
        gameData.gameplayManager.updateCameraY(gameData.menuManager.menus[GameState::levelSelect].buttons[gameData.menuManager.menus[GameState::levelSelect].menuPos].pos.y,0,1000000);
    }

    gameData.musicManager.cleanUpSounds();
}

void render(MainGameElements& gameElements, GameData& gameData, float dt){
    gameElements.window.clear(sf::Color::Black);

    sf::View gameplayView = gameElements.window.getView();
    gameElements.window.setView(makeLogicalView(gameElements.window.getSize()));

    //jakieś ui

    gameElements.window.setView(gameplayView);

    if(gameData.gameState == GameState::gameplay){
        if(gameData.gameplayManager.levelManager.pojawionaKolumna==gameData.gameplayManager.levelManager.LevelTemplate.size()){
            gameData.visualManager.menuVisualManager.drawBackground(dt,0);
        }
        else{
            gameData.visualManager.menuVisualManager.drawBackground(dt,gameData.gameplayManager.levelManager.levelSpeed*0.2f);
        }
        gameData.visualManager.gameVisualManager.drawLevelObjects();
        gameData.visualManager.gameVisualManager.drawPlayer(dt, gameData.visualManager.gameVisualManager.texturesRotation);
    }
    else if(gameData.gameState == GameState::paused){
        gameData.visualManager.menuVisualManager.drawBackground(dt,0);
        gameData.visualManager.gameVisualManager.drawLevelObjects();
        gameData.visualManager.gameVisualManager.drawPlayer(dt, gameData.visualManager.gameVisualManager.texturesRotation);
        gameData.visualManager.menuVisualManager.drawMenus();
    }
    else{
        gameData.visualManager.menuVisualManager.drawBackground(dt,50);
        gameData.visualManager.menuVisualManager.drawMenus();
    }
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

        render(gameElements, gameData, dt);
    }
    
    return 0;
}