#pragma once
#include <iostream>

using namespace std;

class Matrix {
private:
    int* data; // Вказівник на масив даних (сплющена матриця) [cite: 1230]
    int rows;  // Кількість рядків
    int cols;  // Кількість стовпців

public:
    // Конструктори [cite: 1230-1233]
    Matrix();                               // Без параметрів
    Matrix(int size);                       // З одним параметром (квадратна матриця)
    Matrix(int rows, int cols);             // З двома параметрами
    Matrix(const Matrix& other);            // Конструктор копіювання

    // Деструктор [cite: 1233]
    ~Matrix();

    // Перевантаження операторів [cite: 1234]
    Matrix& operator=(const Matrix& other); // Присвоєння

    // Арифметичні операції
    friend Matrix operator+(const Matrix& left, const Matrix& right);
    friend Matrix operator-(const Matrix& left, const Matrix& right);
    friend Matrix operator*(const Matrix& left, const Matrix& right);

    // Складені операції присвоєння
    Matrix& operator+=(const Matrix& other);
    Matrix& operator-=(const Matrix& other);
    Matrix& operator*=(const Matrix& other);

    // Потокові операції [cite: 1234]
    friend istream& operator>>(istream& is, Matrix& matrix);
    friend ostream& operator<<(ostream& os, const Matrix& matrix);

    // Допоміжний метод для отримання елементу (безпечний доступ)
    int& at(int row, int col);
    const int& at(int row, int col) const;
};