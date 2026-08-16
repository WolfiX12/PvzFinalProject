#pragma once

#include <SFML/Graphics.hpp>

struct ButtonStyle {
    // Цвет обычной кнопки
    sf::Color normalColor = sf::Color::White;

    // Цвет при наведении
    sf::Color hoverColor = sf::Color::White;

    // Цвет при нажатии
    sf::Color pressedColor = sf::Color::White;

    // Масштаб
    float normalScale = 1.0f;
    float hoverScale = 1.05f;
    float pressedScale = 0.95f;

    // Скорость анимации
    float animationSpeed = 12.0f;

    // Включение/выключение анимаций
    bool hoverAnimation = true;
    bool pressAnimation = true;
};