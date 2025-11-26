#include <iostream>
#include "Matrix.h"
#include <windows.h> // Для налаштування кирилиці

using namespace std;

int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    cout << "=== Створення матриць ===" << endl;
    Matrix m1(2, 2);
    Matrix m2(2, 2);
    Matrix m3(2, 3); // Для тесту множення

    cout << "Введіть матрицю M1:" << endl;
    cin >> m1;
    cout << "Матриця M1:" << endl << m1 << endl;

    cout << "Введіть матрицю M2:" << endl;
    cin >> m2;
    cout << "Матриця M2:" << endl << m2 << endl;

    cout << "=== Тест додавання (M1 + M2) ===" << endl;
    Matrix sum = m1 + m2;
    cout << sum << endl;

    cout << "=== Тест віднімання (M1 - M2) ===" << endl;
    Matrix sub = m1 - m2;
    cout << sub << endl;

    cout << "=== Тест складених операторів (M1 += M2) ===" << endl;
    m1 += m2;
    cout << "Нова M1:" << endl << m1 << endl;

    cout << "=== Тест множення (створимо M3 2x3) ===" << endl;
    cout << "Введіть матрицю M3 (2x3):" << endl;
    cin >> m3;

    // M1 зараз 2x2, M3 2x3 -> множення можливе
    Matrix mult = m1 * m3;
    cout << "Результат множення M1 * M3:" << endl << mult << endl;

    return 0;
}