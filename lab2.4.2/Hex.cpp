#include "Hex.h"
#include <algorithm>
#include <cctype>

// Допоміжний метод для оновлення count (видаляє незначащі нулі старших розрядів)
void Hex::clean() {
    while (count > 1 && digits[count - 1] == 0) {
        count--;
    }
}

// Конструктор без аргументів
Hex::Hex() {
    sizeField = MAX_SIZE;
    count = 1;
    digits = new unsigned char[sizeField](); // ініціалізація нулями
}

// Конструктор ініціалізації розміром
Hex::Hex(int initialSize) {
    sizeField = (initialSize > 0 && initialSize <= MAX_SIZE) ? initialSize : MAX_SIZE;
    count = 1;
    digits = new unsigned char[sizeField]();
}

// Конструктор ініціалізації рядком
Hex::Hex(const string& hexStr) {
    sizeField = MAX_SIZE;
    digits = new unsigned char[sizeField]();

    int strLen = hexStr.length();
    count = (strLen < sizeField) ? strLen : sizeField;
    if (count == 0) count = 1; // мінімум 1 цифра (0)

    // Записуємо з кінця рядка (молодша цифра має індекс 0)
    int j = 0;
    for (int i = strLen - 1; i >= 0 && j < count; --i) {
        char c = hexStr[i];
        if (c >= '0' && c <= '9') digits[j++] = c - '0';
        else if (c >= 'A' && c <= 'F') digits[j++] = c - 'A' + 10;
        else if (c >= 'a' && c <= 'f') digits[j++] = c - 'a' + 10;
        else digits[j++] = 0; // ігноруємо некоректні символи, ставимо 0
    }
    clean();
}

// Конструктор копіювання
Hex::Hex(const Hex& other) {
    sizeField = other.sizeField;
    count = other.count;
    digits = new unsigned char[sizeField];
    for (int i = 0; i < sizeField; ++i) {
        digits[i] = other.digits[i];
    }
}

// Деструктор
Hex::~Hex() {
    delete[] digits;
}

// Методи доступу
int Hex::size() const { return sizeField; }
int Hex::getCount() const { return count; }

void Hex::setSize(int newSize) {
    if (newSize <= 0 || newSize > MAX_SIZE) {
        throw invalid_argument("Некоректний розмір масиву!");
    }
    if (newSize == sizeField) return;

    unsigned char* newDigits = new unsigned char[newSize]();
    int minSize = min(count, newSize);
    for (int i = 0; i < minSize; ++i) {
        newDigits[i] = digits[i];
    }
    delete[] digits;
    digits = newDigits;
    sizeField = newSize;
    if (count > sizeField) count = sizeField;
}

void Hex::setCount(int newCount) {
    if (newCount <= 0 || newCount > sizeField) {
        throw invalid_argument("Некоректна кількість елементів!");
    }
    count = newCount;
}

// Оператор присвоєння
Hex& Hex::operator=(const Hex& other) {
    if (this != &other) {
        delete[] digits;
        sizeField = other.sizeField;
        count = other.count;
        digits = new unsigned char[sizeField];
        for (int i = 0; i < sizeField; ++i) digits[i] = other.digits[i];
    }
    return *this;
}

// Індексування
unsigned char& Hex::operator[](int index) {
    if (index < 0 || index >= sizeField) throw out_of_range("Індекс за межами!");
    return digits[index];
}

const unsigned char& Hex::operator[](int index) const {
    if (index < 0 || index >= sizeField) throw out_of_range("Індекс за межами!");
    return digits[index];
}

// Приведення типу до string
Hex::operator string() const {
    string res = "";
    for (int i = count - 1; i >= 0; --i) { // Виводимо з кінця (від старшого до молодшого)
        int val = digits[i];
        res += (val < 10) ? ('0' + val) : ('A' + val - 10);
    }
    return res;
}

// Операції порівняння
bool operator==(const Hex& a, const Hex& b) {
    if (a.count != b.count) return false;
    for (int i = 0; i < a.count; ++i) {
        if (a.digits[i] != b.digits[i]) return false;
    }
    return true;
}

bool operator!=(const Hex& a, const Hex& b) { return !(a == b); }

bool operator<(const Hex& a, const Hex& b) {
    if (a.count != b.count) return a.count < b.count;
    for (int i = a.count - 1; i >= 0; --i) {
        if (a.digits[i] != b.digits[i]) return a.digits[i] < b.digits[i];
    }
    return false;
}

bool operator>(const Hex& a, const Hex& b) { return b < a; }
bool operator<=(const Hex& a, const Hex& b) { return !(b < a); }
bool operator>=(const Hex& a, const Hex& b) { return !(a < b); }

// Арифметика (Дружні)
Hex operator+(const Hex& a, const Hex& b) {
    Hex res(max(a.sizeField, b.sizeField));
    int maxCount = max(a.count, b.count);
    int carry = 0;

    for (int i = 0; i < maxCount || carry; ++i) {
        if (i >= res.sizeField) break; // Запобігання переповненню масиву
        int sum = carry;
        if (i < a.count) sum += a.digits[i];
        if (i < b.count) sum += b.digits[i];

        res.digits[i] = sum % 16;
        carry = sum / 16;
        res.count = i + 1;
    }
    res.clean();
    return res;
}

Hex operator-(const Hex& a, const Hex& b) {
    if (a < b) throw invalid_argument("Результат від'ємний (тип беззнаковий)!");
    Hex res(a.sizeField);
    int borrow = 0;

    for (int i = 0; i < a.count; ++i) {
        int diff = a.digits[i] - borrow;
        if (i < b.count) diff -= b.digits[i];

        if (diff < 0) {
            diff += 16;
            borrow = 1;
        }
        else {
            borrow = 0;
        }
        res.digits[i] = diff;
        res.count = i + 1;
    }
    res.clean();
    return res;
}

Hex operator*(const Hex& a, const Hex& b) {
    Hex res(a.sizeField);
    for (int i = 0; i < a.count; ++i) {
        int carry = 0;
        for (int j = 0; j < b.count; ++j) {
            if (i + j >= res.sizeField) break;
            int sum = res.digits[i + j] + (a.digits[i] * b.digits[j]) + carry;
            res.digits[i + j] = sum % 16;
            carry = sum / 16;
            if (i + j + 1 > res.count) res.count = i + j + 1;
        }
        if (carry > 0 && i + b.count < res.sizeField) {
            res.digits[i + b.count] += carry;
            if (i + b.count + 1 > res.count) res.count = i + b.count + 1;
        }
    }
    res.clean();
    return res;
}

Hex& Hex::operator+=(const Hex& other) {
    *this = *this + other;
    return *this;
}

Hex& Hex::operator-=(const Hex& other) {
    *this = *this - other;
    return *this;
}

// Ввід/Вивід
ostream& operator<<(ostream& out, const Hex& h) {
    out << string(h);
    return out;
}

istream& operator>>(istream& in, Hex& h) {
    string str;
    in >> str;
    h = Hex(str); // Використовуємо конструктор рядка та оператор присвоєння
    return in;
}