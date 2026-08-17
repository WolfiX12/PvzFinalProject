#pragma once

#include "UIElement.hpp"

#include <iostream>

class UIImage : public UIElement {
private:
    sf::Texture texture;
    std::unique_ptr<sf::Sprite> sprite;

public:

    explicit UIImage(
        const UIElementData& data
    )
        : UIElement(data) {

        if (data.texture.empty()) {
            return;
        }

        if (!texture.loadFromFile(data.texture)) {

            std::cerr
                << "Failed to load UI image: "
                << data.texture
                << '\n';

            return;
        }

        sprite =
            std::make_unique<sf::Sprite>(
                texture
            );
    }
    void draw(sf::RenderWindow& window) override {
        if (!sprite) {
            return;
        }

        // Берем РЕАЛЬНЫЙ размер окна в пикселях
        sf::Vector2u winSize = window.getSize();
        float winWidth = static_cast<float>(winSize.x);
        float winHeight = static_cast<float>(winSize.y);

        // Считаем размер в процентах от реального окна
        float width = winWidth * data.size.width;
        float height = winHeight * data.size.height;

        // Позиция центра относительно реального окна
        const float centerX = winWidth * data.position.x;
        const float centerY = winHeight * data.position.y;

        const sf::Vector2u textureSize = texture.getSize();
        if (textureSize.x == 0 || textureSize.y == 0) {
            return;
        }

        sprite->setOrigin({
            static_cast<float>(textureSize.x) / 2.f,
            static_cast<float>(textureSize.y) / 2.f
        });

        sprite->setScale({
            width / static_cast<float>(textureSize.x),
            height / static_cast<float>(textureSize.y)
        });

        sprite->setPosition({
            centerX,
            centerY
        });

        window.draw(*sprite);
    }
};