//////////////////////////////////////////
//  Player
//  -updatowanie gracza, kontrolki, tryby gracza
//
//  -posiadsa klase gracza i jego typy
//////////////////////////////////////////

#include <SFML/Graphics.hpp>
#include <string>
#include <vector>
#include <cmath>

#pragma once

enum class PlayerType{
    cube,
    ship
};

//ogarnia gracza
class PlayerManager{
    public:
    PlayerType type = PlayerType::cube;
};
