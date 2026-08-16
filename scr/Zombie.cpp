#include "../include/Zombie.h"
#include <iostream>

Zombie::Zombie(int hp, int x, int y, int damage, int speed) : Entity(hp, x, y) {
    this->damage = damage;
    this->speed = speed;
}

Zombie::~Zombie() {}

int Zombie::getDamage() const {
    return this->damage;
}

void Zombie::update() {
    // Зомби, в отличие от растений, каждую итерацию двигаются влево (уменьшают свой Х)
    std::cout << "Zombie is moving forward!\n";
    // В будущем здесь будет логика: setX(getX() - speed);
}