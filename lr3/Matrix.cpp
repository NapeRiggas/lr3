#include "Matrix.h"

// --- Конструктори ---

// Конструктор без параметрів (створює пусту матрицю)
Matrix::Matrix() : data(nullptr), rows(0), cols(0) {}

// Конструктор з одним параметром (створює квадратну матрицю size x size)
Matrix::Matrix(int size) : rows(size), cols(size) {
    if (size > 0) {
        data = new int[rows * cols];
        // Ініціалізація нулями
        for (int i = 0; i < rows * cols; i++) data[i] = 0;
    }
    else {
        data = nullptr;
    }
}

// Конструктор з двома параметрами
Matrix::Matrix(int r, int c) : rows(r), cols(c) {
    if (rows > 0 && cols > 0) {
        data = new int[rows * cols];
        for (int i = 0; i < rows * cols; i++) data[i] = 0;
    }
    else {
        data = nullptr;
        rows = 0; cols = 0;
    }
}

// Конструктор копіювання
Matrix::Matrix(const Matrix& other) : rows(other.rows), cols(other.cols) {
    if (other.data) {
        data = new int[rows * cols];
        for (int i = 0; i < rows * cols; i++) {
            data[i] = other.data[i];
        }
    }
    else {
        data = nullptr;
    }
}

// --- Деструктор ---
Matrix::~Matrix() {
    if (data) {
        delete[] data;
    }
}

// --- Оператор присвоєння ---
Matrix& Matrix::operator=(const Matrix& other) {
    if (this == &other) {
        return *this; // Захист від самоприсвоєння
    }

    // Очищення старої пам'яті
    if (data) delete[] data;

    rows = other.rows;
    cols = other.cols;

    if (other.data) {
        data = new int[rows * cols];
        for (int i = 0; i < rows * cols; i++) {
            data[i] = other.data[i];
        }
    }
    else {
        data = nullptr;
    }
    return *this;
}

// --- Арифметичні оператори (дружні функції) ---

Matrix operator+(const Matrix& left, const Matrix& right) {
    if (left.rows != right.rows || left.cols != right.cols) {
        cout << "Error: Dimension mismatch for addition!" << endl;
        return Matrix(); // Повертаємо пусту матрицю у разі помилки
    }
    Matrix result(left.rows, left.cols);
    for (int i = 0; i < left.rows * left.cols; i++) {
        result.data[i] = left.data[i] + right.data[i];
    }
    return result;
}

Matrix operator-(const Matrix& left, const Matrix& right) {
    if (left.rows != right.rows || left.cols != right.cols) {
        cout << "Error: Dimension mismatch for subtraction!" << endl;
        return Matrix();
    }
    Matrix result(left.rows, left.cols);
    for (int i = 0; i < left.rows * left.cols; i++) {
        result.data[i] = left.data[i] - right.data[i];
    }
    return result;
}

Matrix operator*(const Matrix& left, const Matrix& right) {
    if (left.cols != right.rows) {
        cout << "Error: Invalid dimensions for multiplication!" << endl;
        return Matrix();
    }
    Matrix result(left.rows, right.cols);

    for (int i = 0; i < result.rows; i++) {
        for (int j = 0; j < result.cols; j++) {
            int sum = 0;
            for (int k = 0; k < left.cols; k++) {
                // Використовуємо формулу для доступу до одновимірного масиву як до двовимірного
                sum += left.at(i, k) * right.at(k, j);
            }
            result.at(i, j) = sum;
        }
    }
    return result;
}

// --- Складені оператори присвоєння ---

Matrix& Matrix::operator+=(const Matrix& other) {
    *this = *this + other; // Використовуємо вже написаний operator+
    return *this;
}

Matrix& Matrix::operator-=(const Matrix& other) {
    *this = *this - other;
    return *this;
}

Matrix& Matrix::operator*=(const Matrix& other) {
    *this = *this * other;
    return *this;
}

// --- Потокові оператори ---

istream& operator>>(istream& is, Matrix& matrix) {
    cout << "Enter " << matrix.rows * matrix.cols << " elements ("
        << matrix.rows << "x" << matrix.cols << "): ";
    for (int i = 0; i < matrix.rows * matrix.cols; i++) {
        is >> matrix.data[i];
    }
    return is;
}

ostream& operator<<(ostream& os, const Matrix& matrix) {
    for (int i = 0; i < matrix.rows; i++) {
        for (int j = 0; j < matrix.cols; j++) {
            os << matrix.at(i, j) << "\t";
        }
        os << endl;
    }
    return os;
}

// --- Допоміжні методи ---
int& Matrix::at(int row, int col) {
    return data[row * cols + col];
}

const int& Matrix::at(int row, int col) const {
    return data[row * cols + col];
}