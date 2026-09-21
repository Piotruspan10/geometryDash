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

#pragma once

//tekstury do gry są tutaj
struct GameTextures{

};

//ogarnia grafikę gameplayu
class GameVisualManager{
    public:
};


//klasa menu by można byłą ją raz zrobić i potem się nie martić o tworzenie nowych menu
class BaseMenu{
    public:
};

//ogarnia menu
class MenuVisualManager{
    public:
};


//skleja oba visual managery w kupę
class VisualManager{
    public:
    GameVisualManager gameVisualManager;
    MenuVisualManager menuVisualManager;
};