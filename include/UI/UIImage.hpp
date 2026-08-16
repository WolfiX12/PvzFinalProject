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

        constexpr float UI_WIDTH = 1920.f;
        constexpr float UI_HEIGHT = 1080.f;


        // ============================================
        // РАЗМЕР В ВИРТУАЛЬНЫХ КООРДИНАТАХ
        // ============================================

        float width =
            UI_WIDTH * data.size.width;

        float height =
            UI_HEIGHT * data.size.height;


        // ============================================
        // ASPECT RATIO
        // ============================================

        // ============================================
        // ASPECT RATIO
        // ============================================

        // ДОБАВЛЕНА ПРОВЕРКА data.hasAspect
        if (data.hasAspect && data.aspectRatio > 0.f) {
            const float ratio = data.aspectRatio;
            const float widthByHeight = height * ratio;

            if (widthByHeight <= width) {
                width = widthByHeight;
            }
            else {
                height = width / ratio;
            }
        }


        // ============================================
        // ПОЗИЦИЯ
        // ============================================

        const float centerX =
            UI_WIDTH * data.position.x;

        const float centerY =
            UI_HEIGHT * data.position.y;


        const sf::Vector2u textureSize =
            texture.getSize();

        if (
            textureSize.x == 0 ||
            textureSize.y == 0
        ) {
            return;
        }


        // ============================================
        // SPRITE
        // ============================================

        sprite->setOrigin({
            static_cast<float>(
                textureSize.x
            ) / 2.f,

            static_cast<float>(
                textureSize.y
            ) / 2.f
        });


        sprite->setScale({
            width /
                static_cast<float>(
                    textureSize.x
                ),

            height /
                static_cast<float>(
                    textureSize.y
                )
        });


        sprite->setPosition({
            centerX,
            centerY
        });


        window.draw(*sprite);
    }
};