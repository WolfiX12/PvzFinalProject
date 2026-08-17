#pragma once

#include "UIParser.hpp"
#include "UIElement.hpp"

#include <SFML/Graphics.hpp>

#include <functional>
#include <memory>
#include <string>

class UIManager {

private:

    std::unique_ptr<UINode> root;

    std::unique_ptr<UIElement> runtimeRoot;

    sf::View uiView;


    std::unique_ptr<UIElement>
    createElement(
        const UINode& node
    );


    void updateView(
        const sf::RenderWindow& window
    );


public:

    bool load(
        const std::string& filename
    );


    void update(
        float dt
    );


    void handleEvent(
        const sf::Event& event,
        sf::RenderWindow& window
    );


    void draw(
        sf::RenderWindow& window
    );


    bool setButtonCallback(
        const std::string& name,
        std::function<void()> callback
    );
};