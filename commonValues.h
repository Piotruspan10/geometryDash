#include <SFML/Graphics.hpp>
#include <string>
#include <vector>
#include <cmath>

#pragma once

enum class GameState{
    mainMenu,
    levelSelect,
    settings,
    gameplay,
    paused
};

namespace CONST
{
    inline bool debugMode = false;
    static constexpr int framerate = 60;
    static constexpr float windowSizeX=1280;
    static constexpr float windowSizeY=720;
}
