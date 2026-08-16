#pragma once

#include "UIElement.hpp"

#include <iostream>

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


        const sf::FloatRect bounds =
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