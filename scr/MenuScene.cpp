#include "../include/MenuScene.hp"

#include "../include/SceneManager.hpp"
#include "../include/SoundManager.hpp"
#include "../include/GameScene.hp"

#include <iostream>

MenuScene::MenuScene(
    SceneManager* sm,
    SoundManager* snd
)
    : sceneMgr(sm),
      soundMgr(snd)
{

    if (!uiManager.load(
        "assets/ui/menu.gui"
    )) {

        std::cerr
            << "Failed to load GUI\n";

        return;
    }


    // =====================================================
    // PLAY BUTTON
    // =====================================================

    if (!uiManager.setButtonCallback(
        "Play",

        [this]() {

            sceneMgr->changeScene(
                new GameScene(
                    sceneMgr,
                    soundMgr
                )
            );
        }
    )) {

        std::cerr
            << "Play button not found!\n";
    }
}


MenuScene::~MenuScene()
{
}


// =========================================================
// EVENTS
// =========================================================

void MenuScene::handleEvent(
    const sf::Event& event,
    sf::RenderWindow& window
)
{
    uiManager.handleEvent(
        event,
        window
    );
}


// =========================================================
// UPDATE
// =========================================================

void MenuScene::update(
    float dt
)
{
    uiManager.update(
        dt
    );
}


// =========================================================
// DRAW
// =========================================================

void MenuScene::draw(
    sf::RenderWindow& window
)
{
    uiManager.draw(
        window
    );
}


// =========================================================
// ENTER
// =========================================================

void MenuScene::onEnter()
{
    std::cout
        << "MenuScene started!\n";


    if (soundMgr) {

        soundMgr->playMusic(
            "assets/menu_ost.wav",
            true
        );
    }
}


// =========================================================
// EXIT
// =========================================================

void MenuScene::onExit()
{
    std::cout
        << "MenuScene exited!\n";


    if (soundMgr) {

        soundMgr->stopMusic();
    }
}