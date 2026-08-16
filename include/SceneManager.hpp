#pragma once
#include "Scene.hpp"

class SceneManager {
private:
    Scene* currentScene; // Указатель на активную сцену (Полиморфизм)

public:
    SceneManager() : currentScene(nullptr) {}
    
    ~SceneManager() {
        if (currentScene) {
            currentScene->onExit(); // Вызываем перед смертью
            delete currentScene;
        }
    }

    void changeScene(Scene* newScene) {
        if (currentScene != nullptr) {
            currentScene->onExit(); // Завершаем текущую сцену
            delete currentScene;
        }

        currentScene = newScene;

        if (currentScene != nullptr) {
            currentScene->onEnter(); // Запускаем новую сцену!
        }
    }

    void handleEvent(const sf::Event& event, const sf::RenderWindow& window) {
        if (currentScene) currentScene->handleEvent(event, window);
    }

    void update(float dt) {
        if (currentScene) currentScene->update(dt);
    }

    void draw(sf::RenderWindow& window) {
        if (currentScene) currentScene->draw(window);
    }
};