#pragma once // Защита от двойного включения

class Entity {
private:
    int hp;
    int x;
    int y;

public:
    // Конструктор
    Entity(int hp, int x, int y);
    
    // Виртуальный деструктор (обязателен при полиморфизме!)
    virtual ~Entity();

    // Методы-аксесоры (Getters)
    int getHp() const;
    int getX() const;
    int getY() const;

    // Добавляем к существующим методам:
    void setHp(int newHp);

    // Чисто виртуальный метод (делает класс абстрактным)
    virtual void update() = 0;

};