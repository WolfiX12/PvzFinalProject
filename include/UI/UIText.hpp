#pragma once

#include "UIElement.hpp"
#include <iostream>
#include <memory>
#include <algorithm>

class UIText : public UIElement {

private:

    sf::Font font;
    std::unique_ptr<sf::Text> textObject;

public:

    explicit UIText(
        const UIElementData& data
    )
        : UIElement(data) {

        if (!font.openFromFile(
            "assets/fonts/Arial.ttf"
        )) {

            std::cerr
                << "Failed to load UI font\n";

            return;
        }

        textObject =
            std::make_unique<sf::Text>(
                font,
                data.text,
                32
            );

        textObject->setFillColor(
            sf::Color::White
        );
    }


    void draw(
        sf::RenderWindow& window
    ) override {

        if (!textObject) {
            return;
        }

        const sf::Vector2u windowSize =
            window.getSize();


        // =================================================
        // Базовый размер области
        // =================================================

        float width =
            windowSize.x *
            data.size.width;

        float height =
            windowSize.y *
            data.size.height;


        // =================================================
        // Aspect ratio
        // =================================================

        if (data.hasAspect &&
            data.aspectRatio > 0.f) {

            const float aspect =
                data.aspectRatio;

            /*
                aspect = width / height

                Например:

                aspect 4:1
                width = 400
                height = 100
            */

            // Если задана ширина и aspect,
            // высота вычисляется из ширины.
            height =
                width / aspect;
        }


        // =================================================
        // Подбираем размер шрифта
        // =================================================

        unsigned int fontSize =
            static_cast<unsigned int>(
                height
            );

        if (fontSize < 8) {
            fontSize = 8;
        }

        textObject->setCharacterSize(
            fontSize
        );


        // =================================================
        // Получаем реальные размеры текста
        // =================================================

        sf::FloatRect bounds =
            textObject->getLocalBounds();


        // =================================================
        // Масштабируем текст,
        // чтобы он помещался в aspect-область
        // =================================================

        if (bounds.size.x > 0.f &&
            bounds.size.y > 0.f) {

            float scaleX =
                width /
                bounds.size.x;

            float scaleY =
                height /
                bounds.size.y;

            float scale =
                std::min(
                    scaleX,
                    scaleY
                );

            textObject->setScale({
                scale,
                scale
            });
        }


        // =================================================
        // Центрируем текст
        // =================================================

        bounds =
            textObject->getLocalBounds();

        const float centerX =
            windowSize.x *
            data.position.x;

        const float centerY =
            windowSize.y *
            data.position.y;

        textObject->setOrigin({
            bounds.position.x +
                bounds.size.x / 2.f,

            bounds.position.y +
                bounds.size.y / 2.f
        });

        textObject->setPosition({
            centerX,
            centerY
        });


        window.draw(
            *textObject
        );
    }
};