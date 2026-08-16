#pragma once

#include "UINode.hpp"
#include "UIParser.hpp"
#include "UIElement.hpp"

#include <SFML/Graphics.hpp>

#include <memory>
#include <string>

class UIManager {
private:

    std::unique_ptr<UINode> root;

    std::unique_ptr<UIElement> runtimeRoot;


private:

    std::unique_ptr<UIElement>
    createElement(
        const UINode& node
    );

    sf::View uiView;

    sf::Vector2u lastWindowSize{0, 0};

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

    void updateView(
    const sf::RenderWindow& window
    );

    void debugPrint() const;
};