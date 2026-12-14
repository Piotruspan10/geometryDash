#include <SFML/Graphics.hpp>
#include <string>
#include <vector>
#include <cmath>
#include <iostream>
#include <algorithm>

#include "visualManager.h"
#include "../gameplay/gameplayManager.h"
#include "menuManager.h"
#include "../helper/commonValues.h"


float GameVisualManager::liczenieObrotów(float dt, float grawitacjaKości, float mocSkoku){
    float ilośćKlatek=(mocSkoku/(dt*grawitacjaKości))+((mocSkoku-(dt*grawitacjaKości))/(dt*grawitacjaKości));
    float ilośćObrotów=180/ilośćKlatek;
    return ilośćObrotów;
}


void GameVisualManager::LoadTekstury(){
    for(int i=0;i<2;i++){
        menuManager.playerTexturesIndex[PlayerType(i)]=0;
    }

    sf::Texture temp;
    //cube
    int amount=0;
    for(const auto& f : findFiles("assets/textures/player/cube",".png")){
        if(temp.loadFromFile(f.string())==false){
            window.close();
        }
        amount++;
        textures.playerTextures[PlayerType::cube].push_back(temp);
    }
    menuManager.playerTexturesAmount[PlayerType::cube]=amount;
    //ship
    amount=0;
    for(const auto& f : findFiles("assets/textures/player/ship",".png")){
        if(temp.loadFromFile(f.string())==false){
            window.close();
        }
        amount++;
        textures.playerTextures[PlayerType::ship].push_back(temp);
    }
    menuManager.playerTexturesAmount[PlayerType::ship]=amount;


    if(textures.objectTextures[ObjectType::portalShip].loadFromFile("assets/textures/objects/portalShip.png")==false){
        window.close();
    }
    if(textures.objectTextures[ObjectType::portalCube].loadFromFile("assets/textures/objects/portalCube.png")==false){
        window.close();
    }
    if(textures.objectTextures[ObjectType::block].loadFromFile("assets/textures/objects/block.png")==false){
        window.close();
    }
    if(textures.objectTextures[ObjectType::spike].loadFromFile("assets/textures/objects/spike4.png")==false){
        window.close();
    }
    if(textures.objectTextures[ObjectType::shortSpike].loadFromFile("assets/textures/objects/shortSpike.png")==false){
        window.close();
    }
    if(textures.objectTextures[ObjectType::spikeFloor].loadFromFile("assets/textures/objects/podlogaKolcuw.png")==false){
        window.close();
    }
    if(textures.objectTextures[ObjectType::jumpPadYellow].loadFromFile("assets/textures/objects/skokpad.png")==false){
        window.close();
    }
    if(textures.objectTextures[ObjectType::orbYellow].loadFromFile("assets/textures/objects/orb.png")==false){
        window.close();
    }
    if(textures.objectTextures[ObjectType::platform].loadFromFile("assets/textures/objects/polKloc.png")==false){
        window.close();
    }
    if(textures.objectTextures[ObjectType::coin].loadFromFile("assets/textures/objects/coin.png")==false){
        window.close();
    }
    if(textures.objectTextures[ObjectType::orbYellow].loadFromFile("assets/textures/objects/jumpOrb.png")==false){
        window.close();
    }
}


GameVisualManager::GameVisualManager(GameplayManager& gameplayManagerT, GameState& gameStateT, MenuManager& menuManagerT, sf::RenderWindow& windowT)
        : gameplayManager(gameplayManagerT),
            gameState(gameStateT),
            menuManager(menuManagerT),
            window(windowT) {
}

void GameVisualManager::drawLevelObjects(){
   for(auto& o : gameplayManager.levelManager.objects){
        const auto texture = textures.objectTextures.find(o->type);

        //czy jest debug?
        if(CONST::debugMode){
            window.draw(o->hitbox);
            continue;
        }

        //czy jest textura?
        if(texture == textures.objectTextures.end()){
            window.draw(o->hitbox);
            continue;
        }

        //czy rozmiar ma sens?
        const sf::Vector2u textureSize = texture->second.getSize();
        if(textureSize.x == 0 || textureSize.y == 0 ||
           o->textureBox.width <= 0.f || o->textureBox.height <= 0.f){
            window.draw(o->hitbox);
            continue;
        }

        //ustaw wszystko poprawnie
        sf::Sprite sprite(texture->second);
        sprite.setScale(
            o->textureBox.width / static_cast<float>(textureSize.x),
            o->textureBox.height / static_cast<float>(textureSize.y)
        );
        sprite.setOrigin(textureSize.x / 2.f, textureSize.y / 2.f);
        const sf::Vector2f textureCenter{
            o->textureBox.left + o->textureBox.width / 2.f,
            o->textureBox.top + o->textureBox.height / 2.f
        };
        sprite.setPosition(o->hitbox.getTransform().transformPoint(textureCenter));
        sprite.setRotation(o->hitbox.getRotation());

        //specjalnie dla monet
        if(o->type==ObjectType::coin){
            auto& coin = static_cast<Coin&>(*o);
            if (coin.znaleziona==true) {
                sprite.setColor(sf::Color(150,150,150,150));
            }
        }

        window.draw(sprite);
    }
}
void GameVisualManager::drawPlayer(float dt, float rotation){
    if(CONST::debugMode){
        window.draw(gameplayManager.playerManager.hitbox);
        return;
    }

    sf::Sprite playerSprite;
    const auto& player = gameplayManager.playerManager;
    sf::Texture* playerTexture = nullptr;

    auto setCorrectTexture = [this, &playerTexture](PlayerType type){
        if(textures.playerTextures[type].size()>menuManager.playerTexturesIndex[type]){
            playerTexture = &textures.playerTextures[type][menuManager.playerTexturesIndex[type]];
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

    //rotation
    if(gameState==GameState::gameplay){
        if(player.grounded==false && player.type==PlayerType::cube){
            texturesRotation+=liczenieObrotów(dt, player.cubeGravity , player.cubeJumpPower);
            if(texturesRotation>=360) texturesRotation-=360;
        }
        else if(player.grounded==true && player.type==PlayerType::cube){
            if(texturesRotation>=360) texturesRotation-=360;
            if(texturesRotation<45 && texturesRotation>=0 || texturesRotation>=305 && texturesRotation<360) texturesRotation=0;
            else if(texturesRotation<135 && texturesRotation>=45) texturesRotation=90;
            else if(texturesRotation>=135 && texturesRotation<225) texturesRotation=180;
            else if(texturesRotation>=225 && texturesRotation<305) texturesRotation=270;
        }
        if(player.type==PlayerType::ship){
            if(player.speedY>=0){
                texturesRotation=(player.speedY/player.shipMaxVerticalSpeed.first)*(30);
            }
            else{
                texturesRotation=(player.speedY/player.shipMaxVerticalSpeed.second)*(30);
            }
        }
    }
    playerSprite.setRotation(texturesRotation);

    window.draw(playerSprite);
}

MenuVisualManager::MenuVisualManager(GameTextures& gameTexturesT,GameplayManager& gameplayManagerT,MenuManager& menuManagerT, sf::RenderWindow& windowT, GameState& gameStateT)
        : menuManager(menuManagerT),
          window(windowT),
          gameState(gameStateT),
          gameplayManager(gameplayManagerT),
          gameTextures(gameTexturesT) {
}

void MenuVisualManager::LoadTekstury(){
    if(textures.coin.loadFromFile("assets/textures/objects/coin.png")==false){
        window.close();
    }
    if(textures.noCoin.loadFromFile("assets/textures/objects/coin2.png")==false){
        window.close();
    }
    if(textures.background.loadFromFile("assets/textures/UI/background.png")==false){
        window.close();
    }
    else {
        textures.background.setRepeated(true);
    }
    if(textures.buttonBox.loadFromFile("assets/textures/UI/buttonBox.png")==false){
        window.close();
    }
    if(textures.buttonBoxHighlight.loadFromFile("assets/textures/UI/buttonBoxHighlight.png")==false){
        window.close();
    }

    if(textures.playButton.loadFromFile("assets/textures/UI/playButton.png")==false){
        window.close();
    }
    if(textures.skinButton.loadFromFile("assets/textures/UI/skinButton.png")==false){
        window.close();
    }
    if(textures.levelButton.loadFromFile("assets/textures/UI/levelButton.png")==false){
        window.close();
    }
    if(textures.replayButton.loadFromFile("assets/textures/UI/replayButton.png")==false){
        window.close();
    }
    if(textures.settingButton.loadFromFile("assets/textures/UI/settingButton.png")==false){
        window.close();
    }
}

void MenuVisualManager::drawBackground(float dt, float speed){
    const sf::View view = window.getView();
    const sf::Vector2f size = view.getSize();
    const sf::Vector2f center = view.getCenter();

    backgroundOffset = std::fmod(
        backgroundOffset + speed * dt,
        static_cast<float>(textures.background.getSize().x)
    );

    sf::RectangleShape background(size);
    background.setTexture(&textures.background);
    background.setTextureRect(sf::IntRect(
        static_cast<int>(backgroundOffset),
        static_cast<int>(center.y*0.1),
        static_cast<int>(textures.background.getSize().x*2.f),
        static_cast<int>(textures.background.getSize().y*2.f)
    ));
    background.setPosition(center.x - size.x / 2.f, center.y - size.y / 2.f);
    window.draw(background);
}

void MenuVisualManager::resetBackground(){
    backgroundOffset=0;
}

void MenuVisualManager::drawMenus(){
    const auto menuIt = menuManager.menus.find(gameState);
    if(menuIt == menuManager.menus.end()){
        return;
    }
    BaseMenu& menu = menuIt->second;

    switch (gameState)
    {
    case GameState::levelSelect:
        drawLevelMenu(menu);
        break;
    case GameState::skinMenu:
        drawSkinMenu(menu);
        break;
    case GameState::paused:
        drawPauseMenu(menu);
        break;
    case GameState::settings:
        drawSettingsMenu(menu);
        break;
    case GameState::mainMenu:
        drawMainMenu(menu);
        break;
    default:
        for(int i=0;i<menu.buttons.size();i++){
            drawButtonBox(menu.buttons[i].shape,menu.menuPos==i,sf::Color::White);
        }
        break;
    }
}

void MenuVisualManager::drawSettingsMenu(BaseMenu& menu){
    sf::RectangleShape shape;

    sf::Text text;
    text.setFont(font);
    text.setFillColor(sf::Color::White);
    text.setCharacterSize(16);
    text.setOutlineColor(sf::Color::Black);
    text.setOutlineThickness(2);
    for(int i=0;i<11;i++){
        shape.setSize(menu.buttons[i].shape.getSize());
        shape.setPosition(menu.buttons[i].shape.getPosition());
        shape.setOrigin(menu.buttons[i].shape.getOrigin());

        if(menuManager.musicVolume/10>=i){
            drawButtonBox(menu.buttons[i].shape,menu.menuPos==i,sf::Color(100,255,255));
        }
        else{
            drawButtonBox(menu.buttons[i].shape,menu.menuPos==i,sf::Color::White);
        }

        text.setPosition(menu.buttons[i].shape.getPosition()+sf::Vector2f(-16,-12));
        text.setString(std::to_string(i*10) + "%");
        window.draw(text);
    }

    drawButtonBox(menu.buttons[11].shape,menu.menuPos == 11,sf::Color::White);

    text.setCharacterSize(20);
    text.setPosition(menu.buttons[11].shape.getPosition()+sf::Vector2f(-16,-12));
    if(CONST::debugMode) text.setString("ON");
    else text.setString("OFF");
    window.draw(text);

    if(menuManager.areYouSure){
        drawButtonBox(menu.buttons[12].shape,menu.menuPos==12,sf::Color::Red);
    }
    else{
        drawButtonBox(menu.buttons[12].shape,menu.menuPos==12,sf::Color::White);
    }
    

    text.setCharacterSize(30);
    text.setPosition(sf::Vector2f(250,menu.buttons[0].shape.getPosition().y-14.f));
    text.setString("Sound volume:");
    window.draw(text);

    text.setCharacterSize(30);
    text.setPosition(sf::Vector2f(250,menu.buttons[11].shape.getPosition().y-14.f));
    text.setString("Developer debug mode:");
    window.draw(text);

    text.setCharacterSize(30);
    text.setPosition(sf::Vector2f(250,menu.buttons[12].shape.getPosition().y-14.f));
    if(!menuManager.areYouSure){
        text.setString("PERMANENTLY delete all progress:");
    } 
    else{
        text.setString("ARE YOU REALLY SURE?");
    } 
    window.draw(text);
}

void MenuVisualManager::drawMainMenu(BaseMenu& menu){
    for(int i=0;i<menu.buttons.size();i++){
        drawButtonBox(menu.buttons[i].shape,menu.menuPos==i,sf::Color::White);
    }
    if(menu.buttons.size()<3) return;

    sf::Sprite buttonSprite;

    buttonSprite.setTexture(textures.playButton);
    buttonSprite.setPosition(menu.buttons[0].pos);
    buttonSprite.setOrigin(sf::Vector2f(textures.playButton.getSize())/2.f);
    window.draw(buttonSprite);

    buttonSprite.setTexture(textures.skinButton);
    buttonSprite.setPosition(menu.buttons[1].pos);
    buttonSprite.setOrigin(sf::Vector2f(textures.skinButton.getSize())/2.f);
    window.draw(buttonSprite);

    buttonSprite.setTexture(textures.settingButton);
    buttonSprite.setPosition(menu.buttons[2].pos);
    buttonSprite.setOrigin(sf::Vector2f(textures.settingButton.getSize())/2.f);
    window.draw(buttonSprite);
}

void MenuVisualManager::drawSkinMenu(BaseMenu& menu){
    sf::Text SkinSelectText;
    SkinSelectText.setFont(font);
    SkinSelectText.setFillColor(sf::Color::White);

    SkinSelectText.setOutlineColor(sf::Color::Black);
    SkinSelectText.setOutlineThickness(2);

    SkinSelectText.setPosition(sf::Vector2f(360,50));
    SkinSelectText.setCharacterSize(60);
    SkinSelectText.setString("Select your skins:");
    window.draw(SkinSelectText);


    PlayerType type=PlayerType(0);
    int counter=0;

    sf::RectangleShape shape;
    shape.setOutlineThickness(5);
    shape.setFillColor(sf::Color::Transparent);
    for(int i=0;i<menu.buttons.size();i++){
        if(type>=PlayerType::size) break;

        if(counter>=gameTextures.playerTextures[type].size()){
            type=PlayerType(int(type)+1);
            counter=0;
        }

        shape.setSize(menu.buttons[i].shape.getSize());
        shape.setPosition(menu.buttons[i].shape.getPosition());
        shape.setOrigin(menu.buttons[i].shape.getOrigin());

        if(counter==menuManager.playerTexturesIndex[type]){
            if(menu.menuPos==i){
                shape.setOutlineColor(sf::Color(100,255,100));
            }
            else{
                shape.setOutlineColor(sf::Color(130,190,130));
            }
        }
        else{
            if(menu.menuPos==i){
                shape.setOutlineColor(sf::Color::White);
            }
            else{
                shape.setOutlineColor(sf::Color(150,150,150));
            }
        }
        window.draw(shape);

        counter++;
    }

    type=PlayerType(0);
    counter=0;
    
    for(int i=0;i<menu.buttons.size();i++){
        if(type>=PlayerType::size) break;

        if(counter>=gameTextures.playerTextures[type].size()){
            type=PlayerType(int(type)+1);
            counter=0;
        }

        sf::Sprite skin;
        skin.setTexture(gameTextures.playerTextures[type][counter]);
        skin.setScale(
            128 / static_cast<float>(skin.getTexture()->getSize().x),
            128 / static_cast<float>(skin.getTexture()->getSize().y)
        );
        skin.setOrigin(sf::Vector2f(skin.getTextureRect().width,skin.getTextureRect().height)/2.f);
        skin.setPosition(menu.buttons[i].pos);
        window.draw(skin);

        counter++;
    }
}

void MenuVisualManager::drawLevelMenu(BaseMenu& menu){
    for(int i=0;i<menu.buttons.size();i++){
        if(i>=gameplayManager.levelManager.levelFiles.size()) break;
        int id=-1;

        for(int j=0;j<gameplayManager.levelManager.zapisyPoziomów.size();j++){
            if(gameplayManager.levelManager.zapisyPoziomów[j].tag==gameplayManager.levelManager.levelFiles[i].second){
                id=j;
                break;
            }
        }

        if(id==-1){
            std::cout<<"ERROR COUDNT DISPLAY LEVEL\n";
            return;
        }

        //draw base button TEMP
        drawButtonBox(menu.buttons[i].shape,menu.menuPos==i,sf::Color::White);

        //text na guzikach
        sf::Text buttonText;
        buttonText.setFont(font);
        buttonText.setFillColor(sf::Color::Black);

        buttonText.setPosition(menu.buttons[i].pos-menu.buttons[i].shape.getSize()/2.f + sf::Vector2f(50,10));
        buttonText.setCharacterSize(40);
        buttonText.setString(gameplayManager.levelManager.zapisyPoziomów[id].nazwa);
        window.draw(buttonText);

        buttonText.setPosition(menu.buttons[i].pos-menu.buttons[i].shape.getSize()/2.f + sf::Vector2f(50,50));
        buttonText.setCharacterSize(25);
        buttonText.setString("Level completion: " + std::to_string(gameplayManager.levelManager.zapisyPoziomów[id].procentPrzejścia) + "%");
        window.draw(buttonText);

        //monety
        sf::Sprite coins;
        coins.setScale(1,1);
        for(int j=0;j<gameplayManager.levelManager.zapisyPoziomów[id].monety.size();j++){
            if(gameplayManager.levelManager.zapisyPoziomów[id].monety[j]){
                coins.setTexture(textures.coin);
            }
            else{
                coins.setTexture(textures.noCoin);
            }
            coins.setPosition(sf::Vector2f(menu.buttons[i].pos-menu.buttons[i].shape.getSize()/2.f + sf::Vector2f(600-(gameplayManager.levelManager.zapisyPoziomów[id].monety.size()-j-1)*64.f,20)));
            window.draw(coins);
        }
    }
}

void MenuVisualManager::drawPauseMenu(BaseMenu& menu){
    //żeby zawsze było w tym samym miejscu
    sf::View gameplayView = window.getView();
    window.setView(makeLogicalView(window.getSize()));

    sf::RectangleShape backgroundShadow(sf::Vector2f(CONST::windowSizeX,CONST::windowSizeY));
    backgroundShadow.setPosition(sf::Vector2f(0,0));
    backgroundShadow.setFillColor(sf::Color(100,100,100,100));
    window.draw(backgroundShadow);

    sf::RectangleShape pauseBackground(sf::Vector2f(800,200));
    pauseBackground.setOrigin(pauseBackground.getSize()/2.f);
    pauseBackground.setPosition(sf::Vector2f(CONST::windowSizeX/2.f,270));
    drawButtonBox(pauseBackground,false,sf::Color::White);

    int id=-1;
    for(int j=0;j<gameplayManager.levelManager.zapisyPoziomów.size();j++){
        if(gameplayManager.levelManager.zapisyPoziomów[j].tag==gameplayManager.levelManager.tagAktualnegoLevela){
            id=j;
            break;
        }
    }


    if(id==-1){
        std::cout<<"ERROR COUDNT DISPLAY PAUSE MENU\n";
    }
    else{

        sf::Text pauseText;
        pauseText.setFont(font);
        pauseText.setFillColor(sf::Color::Black);

        pauseText.setPosition(sf::Vector2f(290,180));
        pauseText.setCharacterSize(60);
        pauseText.setString(gameplayManager.levelManager.zapisyPoziomów[id].nazwa);
        window.draw(pauseText);

        pauseText.setPosition(sf::Vector2f(290,245));
        pauseText.setCharacterSize(40);
        pauseText.setString("Best: " + std::to_string(gameplayManager.levelManager.zapisyPoziomów[id].procentPrzejścia) +"%");
        window.draw(pauseText);
    }

    sf::RectangleShape progressBarBackground(sf::Vector2f(700,40));
    progressBarBackground.setOrigin(progressBarBackground.getSize()/2.f);
    progressBarBackground.setPosition(sf::Vector2f(CONST::windowSizeX/2.f,320));
    progressBarBackground.setFillColor(sf::Color::Black);
    window.draw(progressBarBackground);

    if (gameplayManager.levelManager.endLevelDistance > 0.f) {
        const float progress = std::clamp(
            gameplayManager.levelManager.levelProgress / gameplayManager.levelManager.endLevelDistance, 0.f, 1.f);

        sf::RectangleShape progressBar({690.f * progress, 30.f});
        progressBar.setOrigin(0.f, progressBar.getSize().y / 2.f);
        progressBar.setPosition(CONST::windowSizeX / 2.f - 345.f, 320.f);
        progressBar.setFillColor(sf::Color::Blue);
        window.draw(progressBar);
    }

    for(int i=0;i<menu.buttons.size();i++){
        drawButtonBox(menu.buttons[i].shape,menu.menuPos==i,sf::Color::White);
    }

    sf::Text percentText;
    percentText.setFont(font);
    percentText.setFillColor(sf::Color::White);
    percentText.setOutlineThickness(2);
    percentText.setOutlineColor(sf::Color::Black);

    percentText.setPosition(sf::Vector2f(CONST::windowSizeX / 2.f-20.f,300));
    percentText.setCharacterSize(30);
    percentText.setString(std::to_string(static_cast<int>((gameplayManager.levelManager.levelProgress / gameplayManager.levelManager.endLevelDistance)*100)) +"%");
    window.draw(percentText);

    //button textures
    if(menu.buttons.size()<3) return;

    sf::Sprite buttonSprite;

    buttonSprite.setTexture(textures.playButton);
    buttonSprite.setPosition(menu.buttons[0].pos);
    buttonSprite.setOrigin(sf::Vector2f(textures.playButton.getSize())/2.f);
    window.draw(buttonSprite);

    buttonSprite.setTexture(textures.replayButton);
    buttonSprite.setPosition(menu.buttons[1].pos);
    buttonSprite.setOrigin(sf::Vector2f(textures.replayButton.getSize())/2.f);
    window.draw(buttonSprite);

    buttonSprite.setTexture(textures.levelButton);
    buttonSprite.setPosition(menu.buttons[2].pos);
    buttonSprite.setOrigin(sf::Vector2f(textures.levelButton.getSize())/2.f);
    window.draw(buttonSprite);

    window.setView(gameplayView);
}

void MenuVisualManager::drawButtonBox(sf::RectangleShape button, bool highlight, const sf::Color& color){
    const sf::Vector2f topLeft = button.getPosition() - button.getOrigin();
    const sf::Vector2f size = button.getSize();

    sf::Texture& buttonTexture = highlight ? textures.buttonBoxHighlight : textures.buttonBox;
    const sf::Vector2u textureSize = buttonTexture.getSize();

    const float cornerTextureSize = 16;
    //check if texture is good
    if (textureSize.x <= cornerTextureSize*2 || textureSize.y <= cornerTextureSize*2) {
        if(highlight){
            button.setFillColor(sf::Color::Green);
        }
        else{
            button.setFillColor(sf::Color::White);
        }
        window.draw(button);
        return;
    }

    const float cornerSize=16;
    sf::Sprite bSprite;
    bSprite.setTexture(buttonTexture);
    bSprite.setColor(color);

    //check if button isnt too small
    if(size.x<cornerSize*2 || size.y<cornerSize*2){
        if(highlight){
            button.setFillColor(sf::Color::Green);
        }
        else{
            button.setFillColor(sf::Color::White);
        }
        window.draw(button);
        return;
    }

    //----CORNERS----
    bSprite.setScale(cornerSize/cornerTextureSize,cornerSize/cornerTextureSize);

    //top left
    bSprite.setTextureRect(sf::IntRect(0,0,cornerSize,cornerSize));
    bSprite.setPosition(topLeft);
    window.draw(bSprite);

    //top right
    bSprite.setTextureRect(sf::IntRect(textureSize.x-cornerTextureSize,0,cornerSize,cornerSize));
    bSprite.setPosition(sf::Vector2f(topLeft.x+size.x-cornerSize,topLeft.y));
    window.draw(bSprite);

    //bottom left
    bSprite.setTextureRect(sf::IntRect(0,textureSize.y-cornerTextureSize,cornerSize,cornerSize));
    bSprite.setPosition(sf::Vector2f(topLeft.x,topLeft.y+size.y-cornerSize));
    window.draw(bSprite);

    //bottom right
    bSprite.setTextureRect(sf::IntRect(textureSize.x-cornerTextureSize,textureSize.y-cornerTextureSize,cornerSize,cornerSize));
    bSprite.setPosition(sf::Vector2f(topLeft.x+size.x-cornerSize,topLeft.y+size.y-cornerSize));
    window.draw(bSprite);

    //----SIDES----

    //-horizontal-
    bSprite.setScale((size.x-cornerSize*2)/(textureSize.x-cornerTextureSize*2),cornerSize/(textureSize.y-cornerTextureSize*2));

    //top 
    bSprite.setTextureRect(sf::IntRect(cornerTextureSize,0,cornerSize,cornerSize));
    bSprite.setPosition(sf::Vector2f(topLeft.x+cornerSize,topLeft.y));
    window.draw(bSprite);

    //bottom
    bSprite.setTextureRect(sf::IntRect(cornerTextureSize,textureSize.y-cornerTextureSize,cornerSize,cornerSize));
    bSprite.setPosition(sf::Vector2f(topLeft.x+cornerSize,topLeft.y+size.y-cornerSize));
    window.draw(bSprite);


    //-vertical-
    bSprite.setScale(cornerSize/(textureSize.x-cornerTextureSize*2),(size.y-cornerSize*2)/(textureSize.x-cornerTextureSize*2));

    //left
    bSprite.setTextureRect(sf::IntRect(0,cornerTextureSize,cornerSize,cornerSize));
    bSprite.setPosition(sf::Vector2f(topLeft.x,topLeft.y+cornerSize));
    window.draw(bSprite);

    //right
    bSprite.setTextureRect(sf::IntRect(textureSize.x-cornerTextureSize,cornerTextureSize,cornerSize,cornerSize));
    bSprite.setPosition(sf::Vector2f(topLeft.x+size.x-cornerSize,topLeft.y + cornerSize));
    window.draw(bSprite);

    //--MIDDLE--
    bSprite.setScale((size.x-cornerSize*2)/(textureSize.x-cornerTextureSize*2),(size.y-cornerSize*2)/(textureSize.y-cornerTextureSize*2));
    bSprite.setTextureRect(sf::IntRect(cornerTextureSize,cornerTextureSize,cornerSize,cornerSize));
    bSprite.setPosition(sf::Vector2f(topLeft.x + cornerSize,topLeft.y + cornerSize));
    window.draw(bSprite);
}

VisualManager::VisualManager(GameplayManager& gameplayManagerT,GameState& gameStateT, MenuManager& menuManagerT, sf::RenderWindow& windowT)
        : gameplayManager(gameplayManagerT),
            gameState(gameStateT),
            menuManager(menuManagerT),
            window(windowT),
            gameVisualManager(gameplayManager, gameState, menuManager, window),
            menuVisualManager(gameVisualManager.textures,gameplayManager, menuManager, window, gameState) {
}
