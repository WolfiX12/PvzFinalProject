#include <SFML/Graphics.hpp>
#include <iostream>

#include "include/SceneManager.hpp"
#include "include/SoundManager.hpp"
#include "include/MenuScene.hp"

int main() {

    // ============================================
    // ОКНО
    // ============================================

    auto desktop = sf::VideoMode::getDesktopMode();

    sf::RenderWindow window(
        desktop,
        "Plants vs Zombies",
        sf::State::Windowed
    );

    window.setFramerateLimit(60);


    // ============================================
    // ГЛОБАЛЬНЫЕ СИСТЕМЫ
    // ============================================

    SoundManager soundManager;

    SceneManager sceneManager;


    // ============================================
    // МЕНЮ
    // ============================================

    sceneManager.changeScene(
        new MenuScene(
            &sceneManager,
            &soundManager
        )
    );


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

            // Закрытие окна
            if (
                event->is<
                    sf::Event::Closed
                >()
            ) {
                window.close();
            }


            // Изменение размера окна
            if (
                const auto* resized =
                    event->getIf<
                        sf::Event::Resized
                    >()
            ) {

                sf::View view(
                    sf::FloatRect(
                        {0.f, 0.f},
                        {
                            static_cast<float>(
                                resized->size.x
                            ),

                            static_cast<float>(
                                resized->size.y
                            )
                        }
                    )
                );

                window.setView(view);
            }


            // Передаём событие активной сцене
            sceneManager.handleEvent(
                *event,
                window
            );
        }


        // ----------------------------------------
        // UPDATE
        // ----------------------------------------

        sceneManager.update(dt);


        // ----------------------------------------
        // DRAW
        // ----------------------------------------

        window.clear(
            sf::Color(50, 150, 50)
        );

        sceneManager.draw(window);

        window.display();
    }


    return 0;
}