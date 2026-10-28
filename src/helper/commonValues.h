#include <SFML/Graphics.hpp>
#include <string>
#include <vector>
#include <cmath>

#include <filesystem>
#include <algorithm>

#pragma once

enum class GameState{
    mainMenu,
    levelSelect,
    settings,
    gameplay,
    skinMenu,
    paused
};

namespace CONST
{
    inline bool debugMode = false;
    static constexpr int framerate = 60;
    static constexpr float windowSizeX=1280;
    static constexpr float windowSizeY=720;
}



namespace fs = std::filesystem;

inline std::vector<fs::path> findFiles(const fs::path& folder, const fs::path& extension) {
    std::vector<fs::path> files;

    for (const auto& entry : fs::directory_iterator(folder)) {
        if (entry.is_regular_file() && entry.path().extension() == extension) {
            files.push_back(entry.path());
        }
    }

    std::sort(files.begin(), files.end()); // predictable ordering
    return files;
}