#pragma once
#include <iostream>

template <typename T>
class Grid {
private:
    int rows;
    int cols;
    T*** cells; // Двумерный массив указателей

public:
    // Конструктор: выделяем память под поле
    Grid(int r, int c) {
        this->rows = r;
        this->cols = c;
        
        // Создаем массив строк
        cells = new T**[rows];
        for (int i = 0; i < rows; ++i) {
            cells[i] = new T*[cols];
            // Заполняем пустотой (nullptr)
            for (int j = 0; j < cols; ++j) {
                cells[i][j] = nullptr; 
            }
        }
    }

    // Деструктор: обязательно очищаем память, чтобы не было утечек!
    ~Grid() {
        for (int i = 0; i < rows; ++i) {
            delete[] cells[i];
        }
        delete[] cells;
    }

    // Метод для добавления объекта на поле
    void setEntity(int r, int c, T* entity) {
        if (r >= 0 && r < rows && c >= 0 && c < cols) {
            this->cells[r][c] = entity;
        }
    }

    // Метод для получения объекта
    T* getEntity(int r, int c) const {
        if (r >= 0 && r < rows && c >= 0 && c < cols) {
            return this->cells[r][c];
        }
        return nullptr;
    }
};