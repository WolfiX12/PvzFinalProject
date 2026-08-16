#pragma once
#include <SFML/Graphics.hpp>
#include <optional>

class Scene {
public:
    // Виртуальный деструктор обязателен для базового класса!
    virtual ~Scene() = default;

    virtual void onEnter() {} // Вызывается при запуске сцены
    virtual void onExit() {}  // Вызывается перед удалением сцены

    // Три главных метода любого игрового состояния
    virtual void handleEvent(const sf::Event& event, const sf::RenderWindow& window) = 0;
    virtual void update(float dt) = 0;
    virtual void draw(sf::RenderWindow& window) = 0;
};