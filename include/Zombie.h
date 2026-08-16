#pragma once
#include "Entity.h"

class Zombie : public Entity {
private:
    int damage;
    int speed;

public:
    Zombie(int hp, int x, int y, int damage, int speed);
    virtual ~Zombie();

    int getDamage() const;
    
    // Полиморфизм в действии
    void update() override;
};