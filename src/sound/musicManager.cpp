#include "musicManager.h"

MusicManager::MusicManager() {
}

void MusicManager::loadSounds() {
}

void MusicManager::playSound(std::string name, int volume) {
    if(buffers.find(name)==buffers.end()) return;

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
