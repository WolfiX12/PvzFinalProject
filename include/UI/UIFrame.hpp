#pragma once

#include "UIElement.hpp"

#include <functional>
#include <memory>
#include <string>
#include <utility>
#include <vector>

class UIFrame : public UIElement {

private:

    std::vector<
        std::unique_ptr<UIElement>
    > children;


public:

    explicit UIFrame(
        const UIElementData& data
    )
        : UIElement(data)
    {
    }


    void addChild(
        std::unique_ptr<UIElement> child
    ) {

        children.push_back(
            std::move(child)
        );
    }


    bool connectButton(
        const std::string& name,
        std::function<void()> callback
    ) override {

        for (auto& child : children) {

            if (
                child->connectButton(
                    name,
                    callback
                )
            ) {
                return true;
            }
        }

        return false;
    }


    void update(
        float dt
    ) override {

        for (auto& child : children) {
            child->update(dt);
        }
    }


    void handleEvent(
        const sf::Event& event,
        sf::RenderWindow& window
    ) override {

        for (auto& child : children) {

            child->handleEvent(
                event,
                window
            );
        }
    }


    void draw(
        sf::RenderWindow& window
    ) override {

        for (auto& child : children) {

            child->draw(
                window
            );
        }
    }
};