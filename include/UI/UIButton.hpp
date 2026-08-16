#pragma once

#include "UIElement.hpp"
#include "../Button.hpp"

class UIButton : public UIElement {

private:

    Button button;

public:

    explicit UIButton(
        const UIElementData& data
    )
        : UIElement(data),

    button(
{
   data.position.x,
   data.position.y
},

{
   data.size.width,
   data.size.height
},

data.hasAspect
   ? std::optional<float>(data.aspectRatio)
   : std::nullopt
) {

        if (!data.texture.empty()) {

            button.setTexture(
                data.texture
            );
        }
    }


    void update(
        float dt
    ) override {

        button.update(dt);
    }


    void handleEvent(
        const sf::Event& event,
        sf::RenderWindow& window
    ) override {

        button.handleEvent(
            event,
            window
        );
    }


    void draw(
        sf::RenderWindow& window
    ) override {

        button.draw(window);
    }
};