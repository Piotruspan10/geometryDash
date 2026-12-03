#include "musicManager.h"
#include <iostream>

MusicManager::MusicManager() {
}

void MusicManager::loadSounds() {
    if (!buffers["click"].loadFromFile("assets/sounds/buttonClick.wav")) {
        std::cout << "Failed to load sound: assets/sounds/buttonClick.wav" << "\n";
    }
    if (!buffers["enter"].loadFromFile("assets/sounds/enterLevel.mp3")) {
        std::cout << "Failed to load sound: assets/sounds/buttonClick.wav" << "\n";
    }
}

void MusicManager::playSound(std::string name, int volume) {
    if(buffers.find(name)==buffers.end()){
        std::cout<<"failed to play this: "<<name<<"\n";
        return;
    }

    sounds.emplace_back();
    sounds.back().setBuffer(buffers.at(name));
    sounds.back().setVolume(volume);
    sounds.back().play();
}

void MusicManager::cleanUpSounds() {
    sounds.erase(
        std::remove_if(sounds.begin(), sounds.end(),
            [](sf::Sound& s)
            {
                return s.getStatus() == sf::Sound::Stopped;
            }),
        sounds.end()
    );
}

void MusicManager::startBackgroundMusic(std::string name, int volume) {
    backgroundMusic.stop();
    if(backgroundMusic.openFromFile(name)){
        backgroundMusic.setVolume(volume);
        backgroundMusic.setLoop(true);
        backgroundMusic.play();
    }
}

void MusicManager::pauseBackgroundMusic() {
    backgroundMusic.pause();
}
