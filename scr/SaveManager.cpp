#include "../include/SaveManager.h"
#include <fstream>
#include <iostream>

SaveManager::SaveManager(const std::string& file) {
    this->filename = file;
}

SaveManager::~SaveManager() {
    // Здесь нам не нужно вручную чистить память, так как std::string очищается сама.
}

void SaveManager::saveScore(int score) {
    // Открываем файл для записи. 
    // std::ios::trunc означает, что старое содержимое файла удалится, и запишется новое
    std::ofstream outFile(this->filename, std::ios::trunc);

    // Обязательно проверяем, удалось ли открыть файл
    if (outFile.is_open()) {
        outFile << score; // Пишем счет в файл
        outFile.close();  // Закрываем файл
        std::cout << "[Система] Гра збережена. Рахунок: " << score << "\n";
    } else {
        std::cerr << "[Помилка] Не вдалося вiдкрити файл для запису!\n";
    }
}

int SaveManager::loadScore() const {
    // Открываем файл для чтения
    std::ifstream inFile(this->filename);
    int score = 0; // По умолчанию счет равен 0

    if (inFile.is_open()) {
        inFile >> score; // Читаем число из файла в переменную
        inFile.close();
    } else {
        // Если файла еще нет (например, игра запущена впервые)
        std::cout << "[Система] Файл збереження не знайдено. Починаємо з рекордом 0.\n";
    }

    return score;
}