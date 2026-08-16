#include "../include/Peashooter.h"
#include <iostream>

Peashooter::Peashooter(int hp, int x, int y, int cost, int damage) 
    : Plant(hp, x, y, cost) {
    this->attackDamage = damage;
}

Peashooter::~Peashooter() {}

// ТА САМАЯ МЕХАНИКА ВЗАИМОДЕЙСТВИЯ
void Peashooter::shoot(Zombie* target) {
    // Проверяем, существует ли цель (чтобы игра не вылетела)
    if (target != nullptr) {
        // 1. Получаем текущее здоровье зомби (Геттер)
        int currentZombHp = target->getHp();
        
        // 2. Вычисляем новое здоровье
        int newZombHp = currentZombHp - this->attackDamage;
        
        // 3. Устанавливаем новое здоровье зомби (Сеттер)
        target->setHp(newZombHp);

        std::cout << "[Дія] Горохостріл стріляє! Зомбі отримує " 
                  << this->attackDamage << " урону. Залишилось ХП: " 
                  << target->getHp() << "\n";
    }
}

void Peashooter::update() {
    std::cout << "Горохостріл чекає на ціль...\n";
    // В полноценной игре здесь GameManager будет искать зомби на линии
    // и автоматически вызывать this->shoot(найденный_зомби);
}