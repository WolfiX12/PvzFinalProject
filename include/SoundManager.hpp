#pragma once
#include <SFML/Audio.hpp>
#include <unordered_map>
#include <string>
#include <vector>
#include <algorithm>

class SoundManager {
private:
    std::unordered_map<std::string, sf::SoundBuffer> buffers;
    std::vector<sf::Sound> activeSounds;
    sf::Music backgroundMusic;
public:
    // Загрузка звука в память по ключу
    bool loadSound(const std::string& name, const std::string& filepath) {
        sf::SoundBuffer buffer;
        if (!buffer.loadFromFile(filepath)) return false;
        buffers[name] = std::move(buffer);

        return true;
    }

    // Воспроизведение звука
    void play(const std::string& name) {
        auto it = buffers.find(name);
        if (it != buffers.end()) {
            // Удаляем из памяти звуки, которые уже отиграли
            std::erase_if(activeSounds, [](const sf::Sound& sound) {
                return sound.getStatus() == sf::Sound::Status::Stopped;
            });

            // Добавляем и запускаем новый
            activeSounds.emplace_back(it->second);
            activeSounds.back().play();
        }
    }

    bool playMusic(const std::string& filepath, bool loop = true) {
        if (!backgroundMusic.openFromFile(filepath)) {
            return false;
        }
        backgroundMusic.setLooping(loop); // Зациклить трек?
        backgroundMusic.play();
        return true;
    }

    void stopMusic() {
        backgroundMusic.stop();
    }

    void pauseMusic() {
        backgroundMusic.pause();
    }
};