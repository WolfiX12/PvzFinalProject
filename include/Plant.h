#pragma once
#include "Entity.h"

// Plant наследует все от Entity (успадкування)
class Plant : public Entity {
private:
    int cost;

public:
    Plant(int hp, int x, int y, int cost);
    virtual ~Plant();

    int getCost() const;

    // Переопределяем виртуальный метод (Поліморфізм)
    // Ключевое слово override помогает избежать ошибок (оно проверяет, есть ли такой метод в базовом классе)
    void update() override; 
};