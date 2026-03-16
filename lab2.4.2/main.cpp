#include <iostream>
#include <windows.h>
#include "Hex.h"

using namespace std;

#pragma pack(push, 1)
struct HexPacked {
    unsigned char* digits;
    int sizeField;
    int count;
};
#pragma pack(pop)

int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    cout << "=== Демонстрація розміру класу ===" << endl;
    cout << "Розмір класу Hex (звичайний): " << sizeof(Hex) << " байт" << endl;
    cout << "Розмір структури HexPacked (pragma pack(1)): " << sizeof(HexPacked) << " байт" << endl;
    cout << "----------------------------------" << endl;

    // Створення об'єктів різними способами
    Hex h1; // За замовчуванням (0)
    Hex h2(50); // Зі вказаним розміром
    Hex h3("A5"); // За допомогою рядка (165 в десятковій)
    Hex h4 = h3; // Копіювання

    cout << "h1: " << h1 << " (size: " << h1.size() << ", count: " << h1.getCount() << ")" << endl;
    cout << "h3: " << h3 << " (size: " << h3.size() << ", count: " << h3.getCount() << ")" << endl;
    cout << "h4 (копія h3): " << h4 << endl;

    // Арифметика
    Hex a("1A"); // 26
    Hex b("0F"); // 15
    cout << "\n=== Арифметика ===" << endl;
    cout << "a = " << a << ", b = " << b << endl;
    cout << "a + b = " << (a + b) << endl; // 1A + 0F = 29
    cout << "a - b = " << (a - b) << endl; // 1A - 0F = 0B
    cout << "a * b = " << (a * b) << endl; // 1A * 0F = 186

    a += Hex("1");
    cout << "Після a += 1: " << a << endl;

    // Порівняння
    cout << "\n=== Порівняння ===" << endl;
    cout << "a > b: " << (a > b ? "Так" : "Ні") << endl;
    cout << "a == b: " << (a == b ? "Так" : "Ні") << endl;

    // Масив об'єктів
    cout << "\n=== Масив об'єктів ===" << endl;
    Hex arr[3] = { Hex("1"), Hex("2"), Hex("3") };
    for (int i = 0; i < 3; i++) {
        cout << "arr[" << i << "] = " << arr[i] << endl;
    }

    return 0;
}