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

inline sf::FloatRect letterboxViewport(unsigned width, unsigned height) {
    constexpr float aspect = CONST::windowSizeX / CONST::windowSizeY;
    const float windowAspect = static_cast<float>(width) / height;

    sf::FloatRect viewport(0.f, 0.f, 1.f, 1.f);
    if (windowAspect > aspect) {
        viewport.width = aspect / windowAspect;
        viewport.left = (1.f - viewport.width) / 2.f;
    } else {
        viewport.height = windowAspect / aspect;
        viewport.top = (1.f - viewport.height) / 2.f;
    }
    return viewport;
}

inline sf::View makeLogicalView(const sf::Vector2u& windowSize) {
    sf::View view(sf::FloatRect(0.f, 0.f, CONST::windowSizeX, CONST::windowSizeY));
    if (windowSize.x > 0 && windowSize.y > 0) {
        view.setViewport(letterboxViewport(windowSize.x, windowSize.y));
    }
    return view;
}