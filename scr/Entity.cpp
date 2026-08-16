#include "../include/Entity.h"

// Реализация конструктора с использованием this
Entity::Entity(int hp, int x, int y) {
    this->hp = hp;
    this->x = x;
    this->y = y;
}

Entity::~Entity() {
    // Деструктор (пока пустой, но он нужен по заданию)
}

void Entity::setHp(int newHp) {
    this->hp = newHp;

    // Заодно сделаем проверку, чтобы здоровье не уходило в минус
    if (this->hp < 0) {
        this->hp = 0;
    }
}

int Entity::getHp() const {
    return this->hp;
}

int Entity::getX() const {
    return this->x;
}

int Entity::getY() const {
    return this->y;
}