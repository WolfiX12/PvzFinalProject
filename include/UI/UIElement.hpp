#pragma once

#include "UITypes.hpp"

#include <SFML/Graphics.hpp>

#include <functional>
#include <string>

class UIElement {

protected:

    UIElementData data;

public:

    explicit UIElement(
        const UIElementData& data
    )
        : data(data)
    {
    }


    virtual ~UIElement() = default;


    virtual bool connectButton(
        const std::string& name,
        std::function<void()> callback
    ) {
        return false;
    }


    virtual void update(
        float dt
    ) {
    }


    virtual void handleEvent(
        const sf::Event& event,
        sf::RenderWindow& window
    ) {
    }


    virtual void draw(
        sf::RenderWindow& window
    ) = 0;


    const UIElementData& getData() const {
        return data;
    }
};