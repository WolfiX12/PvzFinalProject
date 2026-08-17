#include "UIManager.hpp"

#include "UIFrame.hpp"
#include "UIButton.hpp"
#include "UIImage.hpp"
#include "UIText.hpp"

#include <iostream>
#include <utility>


// =========================================================
// CREATE ELEMENT
// =========================================================

std::unique_ptr<UIElement>
UIManager::createElement(
    const UINode& node
) {

    const UIElementData& data =
        node.getData();


    // =====================================================
    // MAIN SCREEN
    // =====================================================

    if (
        node.getType() ==
        UIElementType::MainScreen
    ) {

        auto frame =
            std::make_unique<UIFrame>(
                data
            );


        for (
            const auto& child :
            node.getChildren()
        ) {

            auto childElement =
                createElement(
                    *child
                );


            if (childElement) {

                frame->addChild(
                    std::move(childElement)
                );
            }
        }


        return frame;
    }


    // =====================================================
    // FRAME
    // =====================================================

    if (
        node.getType() ==
        UIElementType::Frame
    ) {

        auto frame =
            std::make_unique<UIFrame>(
                data
            );


        for (
            const auto& child :
            node.getChildren()
        ) {

            auto childElement =
                createElement(
                    *child
                );


            if (childElement) {

                frame->addChild(
                    std::move(childElement)
                );
            }
        }


        return frame;
    }


    // =====================================================
    // BUTTON
    // =====================================================

    if (
        node.getType() ==
        UIElementType::Button
    ) {

        return std::make_unique<UIButton>(
            data
        );
    }


    // =====================================================
    // IMAGE
    // =====================================================

    if (
        node.getType() ==
        UIElementType::Image
    ) {

        return std::make_unique<UIImage>(
            data
        );
    }


    // =====================================================
    // TEXT
    // =====================================================

    if (
        node.getType() ==
        UIElementType::Text
    ) {

        return std::make_unique<UIText>(
            data
        );
    }


    return nullptr;
}


// =========================================================
// LOAD
// =========================================================

bool UIManager::load(
    const std::string& filename
) {

    try {

        UIParser parser;


        root =
            parser.parseFile(
                filename
            );


        runtimeRoot =
            createElement(
                *root
            );


        return true;
    }

    catch (
        const std::exception& e
    ) {

        std::cerr
            << "UI parse error: "
            << e.what()
            << '\n';

        return false;
    }
}


// =========================================================
// BUTTON CALLBACK
// =========================================================

bool UIManager::setButtonCallback(
    const std::string& name,
    std::function<void()> callback
) {

    if (!runtimeRoot) {
        return false;
    }


    return runtimeRoot->connectButton(
        name,
        std::move(callback)
    );
}


// =========================================================
// UPDATE
// =========================================================

void UIManager::update(
    float dt
) {

    if (!runtimeRoot) {
        return;
    }

    runtimeRoot->update(dt);
}


// =========================================================
// EVENTS
// =========================================================

void UIManager::handleEvent(
    const sf::Event& event,
    sf::RenderWindow& window
) {

    if (!runtimeRoot) {
        return;
    }


    updateView(window);


    const sf::View previousView =
        window.getView();


    window.setView(
        uiView
    );


    runtimeRoot->handleEvent(
        event,
        window
    );


    window.setView(
        previousView
    );
}


// =========================================================
// DRAW
// =========================================================

void UIManager::draw(
    sf::RenderWindow& window
) {

    if (!runtimeRoot) {
        return;
    }


    updateView(window);


    const sf::View previousView =
        window.getView();


    window.setView(
        uiView
    );


    runtimeRoot->draw(
        window
    );


    window.setView(
        previousView
    );
}


// =========================================================
// VIEW
// =========================================================

void UIManager::updateView(
    const sf::RenderWindow& window
) {

    const sf::Vector2u size =
        window.getSize();


    uiView.setCenter({
        static_cast<float>(size.x) / 2.f,
        static_cast<float>(size.y) / 2.f
    });


    uiView.setSize({
        static_cast<float>(size.x),
        static_cast<float>(size.y)
    });


    uiView.setViewport(
        sf::FloatRect(
            {0.f, 0.f},
            {1.f, 1.f}
        )
    );
}