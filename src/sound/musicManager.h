#pragma once
#include <SFML/Audio.hpp>
#include <unordered_map>
#include <vector>
#include <string>

class MusicManager {
public:
    MusicManager();

    sf::Music backgroundMusic;
    int musicVolume = 50;
    std::unordered_map<std::string, sf::SoundBuffer> buffers;
    std::vector<sf::Sound> sounds;

    void loadSounds();
    void playSound(std::string name, int volume);
    void cleanUpSounds();

    void startBackgroundMusic(std::string name, int volume);
    void pauseBackgroundMusic();
};
