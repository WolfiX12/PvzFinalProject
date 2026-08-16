#pragma once
#include "Plant.h"
#include "Zombie.h" // Подключаем класс зомби, чтобы знать, в кого стрелять

class Peashooter : public Plant {
private:
    int attackDamage;

public:
    // Конструктор передает базовые параметры в класс Plant
    Peashooter(int hp, int x, int y, int cost, int damage);
    virtual ~Peashooter();

    // Метод выстрела. Передаем указатель на цель (Zombie*)
    void shoot(Zombie* target);

    // Переопределяем метод update
    void update() override;
};