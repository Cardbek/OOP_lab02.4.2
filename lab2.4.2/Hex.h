#pragma once
#include <iostream>
#include <string>
#include <stdexcept>

using namespace std;

const int MAX_SIZE = 100; // Максимально можливий розмір масиву

class Hex {
private:
    unsigned char* digits; // Вказівник на динамічний масив цифр (0-15)
    int sizeField;         // Встановлена максимальна довжина для цього об'єкта
    int count;             // Фактична кількість цифр у числі

    void clean();          // Допоміжний метод для видалення ведучих нулів

public:
    // --- Конструктори та деструктор ---
    Hex();                               // Без аргументів
    Hex(int initialSize);                // Ініціалізації (задає розмір)
    Hex(const string& hexStr);           // Ініціалізація літерним рядком
    Hex(const Hex& other);               // Копіювання
    ~Hex();                              // Деструктор

    // --- Методи доступу ---
    int size() const;                    // Повертає встановлену довжину
    int getCount() const;
    void setSize(int newSize);           // Метод запису з перевіркою
    void setCount(int newCount);         // Метод запису з перевіркою

    // --- Обов'язкові операції (Методи класу) ---
    Hex& operator=(const Hex& other);
    unsigned char& operator[](int index);
    const unsigned char& operator[](int index) const;
    operator string() const;

    // --- Арифметичні операції з присвоєнням (Методи класу) ---
    Hex& operator+=(const Hex& other);
    Hex& operator-=(const Hex& other);

    // --- Арифметичні операції (Зовнішні дружні функції) ---
    friend Hex operator+(const Hex& a, const Hex& b);
    friend Hex operator-(const Hex& a, const Hex& b);
    friend Hex operator*(const Hex& a, const Hex& b); // Множення

    // --- Операції порівняння (Зовнішні дружні функції) ---
    friend bool operator==(const Hex& a, const Hex& b);
    friend bool operator!=(const Hex& a, const Hex& b);
    friend bool operator<(const Hex& a, const Hex& b);
    friend bool operator>(const Hex& a, const Hex& b);
    friend bool operator<=(const Hex& a, const Hex& b);
    friend bool operator>=(const Hex& a, const Hex& b);

    // --- Ввід / Вивід (Зовнішні дружні функції) ---
    friend ostream& operator<<(ostream& out, const Hex& h);
    friend istream& operator>>(istream& in, Hex& h);
};