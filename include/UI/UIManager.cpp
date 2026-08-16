#include "UIManager.hpp"

#include "UIFrame.hpp"
#include "UIButton.hpp"
#include "UIImage.hpp"
#include "UIText.hpp"

#include <iostream>


std::unique_ptr<UIElement>
UIManager::createElement(
    const UINode& node
) {

    const UIElementData& data =
        node.getData();


    std::unique_ptr<UIElement>
        element;


    // =====================================================
    // MainScreen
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
    // Frame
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
    // Button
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
    // Image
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
    // Text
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

    window.setView(uiView);

    runtimeRoot->handleEvent(
        event,
        window
    );

    window.setView(previousView);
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

    window.setView(uiView);

    runtimeRoot->draw(window);

    window.setView(previousView);
}

void UIManager::updateView(
    const sf::RenderWindow& window
) {
    const sf::Vector2u size =
        window.getSize();

    if (size == lastWindowSize) {
        return;
    }

    lastWindowSize = size;

    // ============================================
    // ВИРТУАЛЬНОЕ РАЗРЕШЕНИЕ UI
    // ============================================

    constexpr float UI_WIDTH = 1920.f;
    constexpr float UI_HEIGHT = 1080.f;


    // View всегда 800x600
    uiView.setCenter({
        UI_WIDTH / 2.f,
        UI_HEIGHT / 2.f
    });

    uiView.setSize({
        UI_WIDTH,
        UI_HEIGHT
    });


    // ============================================
    // СОХРАНЯЕМ ПРОПОРЦИИ
    // ============================================

    const float windowRatio =
        static_cast<float>(size.x) /
        static_cast<float>(size.y);

    const float uiRatio =
        UI_WIDTH / UI_HEIGHT;


    sf::FloatRect viewport;


    if (windowRatio > uiRatio) {

        // Окно шире UI
        //
        // например:
        // 1920x1080
        //
        // UI остаётся 800x600
        // по центру

        const float width =
            uiRatio / windowRatio;

        viewport = sf::FloatRect(
     {
         (1.f - width) / 2.f,
         0.f
     },
     {
         width,
         1.f
     }
 );

    }
    else {

        // Окно выше/уже UI

        const float height =
            windowRatio / uiRatio;

        viewport = sf::FloatRect(
     {
         0.f,
         (1.f - height) / 2.f
     },
     {
         1.f,
         height
     }
 );
    }


    uiView.setViewport(
        viewport
    );
}