#include "MenuScene.hp"
#include <iostream>

// Заглушка для игровой сцены (создай пустой класс GameScene.hpp по аналогии, чтобы не было ошибки)
// #include "GameScene.hpp" 

MenuScene::MenuScene(SceneManager* sm, SoundManager* snd) {
    this->sceneMgr = sm;
    this->soundMgr = snd;

}

MenuScene::~MenuScene() {
}

void MenuScene::handleEvent(const sf::Event& event, const sf::RenderWindow& window) {
    for (Button* btn : buttons) {
        btn->handleEvent(event, window);
    }
}

void MenuScene::update(float dt) {
    for (Button* btn : buttons) {
        btn->update(dt);
    }
}

void MenuScene::draw(sf::RenderWindow& window) {
    for (Button* btn : buttons) {
        btn->draw(window);
    }
}

void MenuScene::onEnter() {
    std::cout << "Сцена Меню загружена!\n";
    // Включаем главную тему, передаем true для зацикливания
    soundMgr->playMusic("assets/menu_ost.wav", true);
}

void MenuScene::onExit() {
    std::cout << "Выходим из Меню...\n";
     soundMgr->stopMusic(); // Останавливаем музыку меню перед игрой
}