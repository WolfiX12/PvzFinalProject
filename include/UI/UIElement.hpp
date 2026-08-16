#pragma once

#include "UITypes.hpp"

#include <SFML/Graphics.hpp>

class UIElement {

protected:

    UIElementData data;


public:

    explicit UIElement(
        const UIElementData& data
    )
        : data(data) {}


    virtual ~UIElement() = default;


    // =====================================================
    // UPDATE
    // =====================================================

    virtual void update(
        float dt
    ) {}


    // =====================================================
    // EVENTS
    // =====================================================

    virtual void handleEvent(
        const sf::Event& event,
        sf::RenderWindow& window
    ) {}


    // =====================================================
    // DRAW
    // =====================================================

    virtual void draw(
        sf::RenderWindow& window
    ) = 0;


    // =====================================================
    // DATA
    // =====================================================

    const UIElementData& getData() const {
        return data;
    }
};