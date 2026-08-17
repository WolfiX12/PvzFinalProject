#pragma once

#include "Scene.hpp"

class SceneManager {
private:
    Scene* currentScene = nullptr;

public:
    ~SceneManager() {
        delete currentScene;
    }

    void changeScene(Scene* newScene) {
        if (currentScene) {
            currentScene->onExit();
            delete currentScene;
        }

        currentScene = newScene;

        if (currentScene) {
            currentScene->onEnter();
        }
    }

    void handleEvent(
        const sf::Event& event,
        sf::RenderWindow& window
    ) {
        if (currentScene) {
            currentScene->handleEvent(
                event,
                window
            );
        }
    }

    void update(float dt) {
        if (currentScene) {
            currentScene->update(dt);
        }
    }

    void draw(sf::RenderWindow& window) {
        if (currentScene) {
            currentScene->draw(window);
        }
    }
};