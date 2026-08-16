#pragma once
#include <string>

class SaveManager {
private:
    std::string filename; // Инкапсулируем путь к файлу сохранения

public:
    // Конструктор, в который мы передаем имя файла (например "save.txt")
    SaveManager(const std::string& file);
    ~SaveManager();

    // Метод для сохранения текущего счета
    void saveScore(int score);

    // Метод для загрузки рекорда (возвращает счет или 0, если файла нет)
    int loadScore() const;
};