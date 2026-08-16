#include "../include/Plant.h"
#include <iostream>

// Вызываем конструктор базового класса Entity, передавая ему hp, x, y
Plant::Plant(int hp, int x, int y, int cost) : Entity(hp, x, y) {
    this->cost = cost; // Инициализируем свое уникальное поле
}

Plant::~Plant() {}

int Plant::getCost() const {
    return this->cost;
}

void Plant::update() {
    // Базовое поведение для всех растений
    std::cout << "Plant at (" << getX() << ", " << getY() << ") is standing still.\n";
}