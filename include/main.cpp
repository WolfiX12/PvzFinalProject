#include <SFML/Graphics.hpp>
#include <iostream>

#include "UI/UIManager.hpp"

int main() {

    // ============================================
    // ОКНО
    // ============================================

    sf::RenderWindow window(
        sf::VideoMode({800, 600}),
        "Plants vs Zombies"
    );

    window.setFramerateLimit(60);


    // ============================================
    // UI
    // ============================================

    UIManager uiManager;

    if (!uiManager.load(
        "assets/ui/menu.gui"
    )) {

        std::cerr
            << "Failed to load GUI\n";

        return 1;
    }


    // ============================================
    // CLOCK
    // ============================================

    sf::Clock clock;


    // ============================================
    // GAME LOOP
    // ============================================

    while (window.isOpen()) {

        float dt =
            clock.restart().asSeconds();


        // ----------------------------------------
        // EVENTS
        // ----------------------------------------

        while (
            const std::optional event =
                window.pollEvent()
        ) {

            if (
                event->is<
                    sf::Event::Closed
                >()
            ) {
                window.close();
            }


            uiManager.handleEvent(
                *event,
                window
            );
        }


        // ----------------------------------------
        // UPDATE
        // ----------------------------------------

        uiManager.update(dt);


        // ----------------------------------------
        // DRAW
        // ----------------------------------------

        window.clear(
            sf::Color(50, 150, 50)
        );


        uiManager.draw(
            window
        );


        window.display();
    }


    return 0;
}