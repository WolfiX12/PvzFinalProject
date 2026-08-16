#pragma once

#include <SFML/Graphics.hpp>

#include <cmath>
#include <optional>
#include <string>

#include "Signals.hpp"
#include "ButtonStyle.hpp"

class Button {

private:

    // =====================================================
    // ВИРТУАЛЬНОЕ РАЗРЕШЕНИЕ UI
    // =====================================================

    static constexpr float UI_WIDTH = 800.f;
    static constexpr float UI_HEIGHT = 600.f;


    // =====================================================
    // ПОЗИЦИЯ И РАЗМЕР
    // =====================================================

    // Центр кнопки:
    // 0.0 = начало
    // 0.5 = центр
    // 1.0 = конец

    sf::Vector2f relPos;


    // Максимальный размер:
    // 0.4 = 40% виртуальной ширины
    // 0.1 = 10% виртуальной высоты

    sf::Vector2f relSize;


    // =====================================================
    // ASPECT RATIO
    // =====================================================

    // nullopt = aspect не используется

    std::optional<float> aspectRatio;


    // =====================================================
    // ВИД
    // =====================================================

    sf::RectangleShape shape;


    // Картинка кнопки

    std::optional<sf::Texture> texture;
    std::optional<sf::Sprite> sprite;


    // =====================================================
    // СТИЛЬ
    // =====================================================

    ButtonStyle style;


    // =====================================================
    // СОСТОЯНИЯ
    // =====================================================

    bool hovered = false;
    bool pressed = false;


    // =====================================================
    // АНИМАЦИЯ
    // =====================================================

    float currentScale = 1.f;


private:

    // =====================================================
    // ANIMATION
    // =====================================================

    void updateAnimation(float dt) {

        float targetScale =
            style.normalScale;


        if (
            pressed &&
            style.pressAnimation
        ) {

            targetScale =
                style.pressedScale;
        }

        else if (
            hovered &&
            style.hoverAnimation
        ) {

            targetScale =
                style.hoverScale;
        }


        const float difference =
            targetScale -
            currentScale;


        currentScale +=
            difference *
            style.animationSpeed *
            dt;


        if (
            std::abs(difference) <
            0.001f
        ) {

            currentScale =
                targetScale;
        }
    }


    // =====================================================
    // SIZE
    // =====================================================

    sf::Vector2f calculateSize() const {

        float width =
            UI_WIDTH *
            relSize.x;


        float height =
            UI_HEIGHT *
            relSize.y;


        // =============================================
        // ASPECT
        // =============================================

        if (
            aspectRatio.has_value() &&
            aspectRatio.value() > 0.f
        ) {

            const float ratio =
                aspectRatio.value();


            const float widthByHeight =
                height * ratio;


            if (
                widthByHeight <= width
            ) {

                width =
                    widthByHeight;

            }
            else {

                height =
                    width / ratio;
            }
        }


        return {
            width,
            height
        };
    }


    // =====================================================
    // CENTER
    // =====================================================

    sf::Vector2f getCenter() const {

        return {
            UI_WIDTH * relPos.x,
            UI_HEIGHT * relPos.y
        };
    }


    // =====================================================
    // UPDATE SHAPE
    // =====================================================

    void updateShape() {

        const sf::Vector2f baseSize =
            calculateSize();


        const sf::Vector2f center =
            getCenter();


        const float width =
            baseSize.x *
            currentScale;


        const float height =
            baseSize.y *
            currentScale;


        // =============================================
        // IMAGE BUTTON
        // =============================================

        if (
            sprite.has_value()
        ) {

            sf::Sprite& currentSprite =
                sprite.value();


            const sf::Vector2u textureSize =
                texture->getSize();


            if (
                textureSize.x == 0 ||
                textureSize.y == 0
            ) {
                return;
            }


            currentSprite.setOrigin({

                static_cast<float>(
                    textureSize.x
                ) / 2.f,

                static_cast<float>(
                    textureSize.y
                ) / 2.f
            });


            currentSprite.setScale({

                width /
                    static_cast<float>(
                        textureSize.x
                    ),

                height /
                    static_cast<float>(
                        textureSize.y
                    )
            });


            currentSprite.setPosition(
                center
            );


            return;
        }


        // =============================================
        // NORMAL BUTTON
        // =============================================

        shape.setSize({
            width,
            height
        });


        shape.setOrigin({
            width / 2.f,
            height / 2.f
        });


        shape.setPosition(
            center
        );
    }


    // =====================================================
    // GET BOUNDS
    // =====================================================

    bool contains(
        const sf::Vector2f& point
    ) const {

        if (
            sprite.has_value()
        ) {

            return sprite
                ->getGlobalBounds()
                .contains(point);
        }


        return shape
            .getGlobalBounds()
            .contains(point);
    }


public:

    // =====================================================
    // SIGNAL
    // =====================================================

    Signal<> onClick;


    // =====================================================
    // CONSTRUCTOR
    // =====================================================

    Button(
      sf::Vector2f pos,
      sf::Vector2f size,
      std::optional<float> ratio
    )
      : relPos(pos),
        relSize(size),
        aspectRatio(ratio) {

        shape.setFillColor(
            style.normalColor
        );
    }


    // =====================================================
    // CONSTRUCTOR + ASPECT
    // =====================================================

    Button(
        sf::Vector2f pos,
        sf::Vector2f size,
        float ratio
    )
        : relPos(pos),
          relSize(size) {

        // ВАЖНО:
        // ratio <= 0 означает,
        // что aspect НЕ используется.

        if (ratio > 0.f) {
            aspectRatio = ratio;
        }
        else {
            aspectRatio =
                std::nullopt;
        }


        shape.setFillColor(
            style.normalColor
        );
    }


    // =====================================================
    // TEXTURE
    // =====================================================

    bool setTexture(
        const std::string& filename
    ) {

        sf::Texture newTexture;


        if (
            !newTexture.loadFromFile(
                filename
            )
        ) {

            return false;
        }


        texture =
            std::move(newTexture);


        sprite.emplace(
            texture.value()
        );


        return true;
    }


    // =====================================================
    // STYLE
    // =====================================================

    void setStyle(
        const ButtonStyle& newStyle
    ) {

        style =
            newStyle;


        shape.setFillColor(
            style.normalColor
        );
    }


    // =====================================================
    // UPDATE
    // =====================================================

    void update(
        float dt
    ) {

        updateAnimation(dt);
    }


    // =====================================================
    // EVENTS
    // =====================================================

    void handleEvent(
        const sf::Event& event,
        const sf::RenderWindow& window
    ) {

        // =============================================
        // MOUSE MOVE
        // =============================================

        if (
            const auto* mouseMoved =
                event.getIf<
                    sf::Event::MouseMoved
                >()
        ) {

            const sf::Vector2f mousePosition =
                window.mapPixelToCoords(
                    mouseMoved->position
                );


            hovered =
                contains(
                    mousePosition
                );
        }


        // =============================================
        // MOUSE PRESS
        // =============================================

        if (
            const auto* mousePressed =
                event.getIf<
                    sf::Event::MouseButtonPressed
                >()
        ) {

            if (
                mousePressed->button ==
                sf::Mouse::Button::Left
            ) {

                const sf::Vector2f mousePosition =
                    window.mapPixelToCoords({
                        mousePressed->position.x,
                        mousePressed->position.y
                    });


                if (
                    contains(
                        mousePosition
                    )
                ) {

                    pressed = true;
                }
            }
        }


        // =============================================
        // MOUSE RELEASE
        // =============================================

        if (
            const auto* mouseReleased =
                event.getIf<
                    sf::Event::MouseButtonReleased
                >()
        ) {

            if (
                mouseReleased->button ==
                sf::Mouse::Button::Left
            ) {

                const bool shouldClick =
                    pressed &&
                    hovered;


                pressed = false;


                if (shouldClick) {
                    onClick.emit();
                }
            }
        }
    }


    // =====================================================
    // DRAW
    // =====================================================

    void draw(
        sf::RenderWindow& window
    ) {

        updateShape();


        if (
            sprite.has_value()
        ) {

            window.draw(
                sprite.value()
            );

            return;
        }


        window.draw(
            shape
        );
    }
};