#pragma once

#include "UIElement.hpp"
#include "../Button.hpp"

#include <functional>
#include <optional>
#include <utility>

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
                  ? std::optional<float>(
                        data.aspectRatio
                    )
                  : std::nullopt
          )
    {
        if (!data.texture.empty()) {

            button.setTexture(
                data.texture
            );
        }
    }


    bool connectButton(
        const std::string& name,
        std::function<void()> callback
    ) override {

        if (data.name != name) {
            return false;
        }

        button.onClick.connect(
            std::move(callback)
        );

        return true;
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