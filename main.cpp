#include "Triangle.h"

#include <iostream>
#include <string>
#include <typeinfo>

namespace {
    struct TrianglePlainLayout {
        double first;
        double second;
    };

#pragma pack(push, 1)
    struct TrianglePackedLayout {
        double first;
        double second;
    };
#pragma pack(pop)

    void printSeparator() {
        std::cout << "\n----------------------------------------\n";
    }
}

int main() {
    using std::bad_exception;
    using std::cout;
    using std::endl;
    using std::exception;
    using std::invalid_argument;
    using std::logic_error;
    using std::string;

    cout << "Лабораторна робота 2.1, варіант 13" << endl;
    cout << "Клас Triangle для прямокутного трикутника" << endl;

    printSeparator();
    cout << "Розмір класу без #pragma pack(1): " << sizeof(TrianglePlainLayout) << " байт" << endl;
    cout << "Розмір класу з #pragma pack(1):  " << sizeof(TrianglePackedLayout) << " байт" << endl;
    cout << "Фактичний розмір Triangle:       " << sizeof(Triangle) << " байт" << endl;

    printSeparator();
    cout << "Створення об'єктів різними способами" << endl;
    Triangle t1;
    Triangle t2(3.0, 4.0);
    Triangle t3(t2);
    Triangle t4 = makeTriangle(5.0, 12.0);
    Triangle t5;

    cout << "t1 (конструктор без аргументів): " << t1 << endl;
    cout << "t2 (конструктор ініціалізації): " << t2 << endl;
    cout << "t3 (конструктор копіювання): " << t3 << endl;
    cout << "t4 (через makeTriangle): " << t4 << endl;

    t1 = t2;
    cout << "t1 після операції присвоєння: " << t1 << endl;

    printSeparator();
    cout << "Доступ до полів і звичайні методи" << endl;
    cout << "t2.getFirst() = " << t2.getFirst() << endl;
    cout << "t2.getSecond() = " << t2.getSecond() << endl;
    cout << "t2.hypotenuse() = " << t2.hypotenuse() << endl;
    t2.Display();
    cout << "Перетворення у рядок: " << string(t2) << endl;

    printSeparator();
    cout << "Інкремент і декремент" << endl;
    cout << "Початково: " << t2 << endl;
    cout << "++t2 = " << ++t2 << endl;
    cout << "t2++ = " << t2++ << endl;
    cout << "Після t2++: " << t2 << endl;
    cout << "--t2 = " << --t2 << endl;
    cout << "t2-- = " << t2-- << endl;
    cout << "Після t2--: " << t2 << endl;

    printSeparator();
    cout << "Масиви об'єктів" << endl;
    Triangle staticArray[3] = {
        Triangle(6.0, 8.0),
        Triangle(8.0, 15.0),
        Triangle(7.0, 24.0)
    };
    for (int i = 0; i < 3; ++i) {
        cout << "staticArray[" << i << "] = " << staticArray[i] << endl;
    }

    Triangle* dynamicArray = new Triangle[2];
    dynamicArray[0].Init(9.0, 12.0);
    dynamicArray[1] = makeTriangle(12.0, 16.0);
    for (int i = 0; i < 2; ++i) {
        cout << "dynamicArray[" << i << "] = " << dynamicArray[i] << endl;
    }
    delete[] dynamicArray;

    printSeparator();
    cout << "Введення з клавіатури через operator>>" << endl;
    try {
        std::cin >> t5;
        cout << "Ви ввели: " << t5 << endl;
    } catch (const exception& ex) {
        cout << "Помилка під час operator>>: " << ex.what() << endl;
        std::cin.clear();
    }

    printSeparator();
    cout << "Введення з клавіатури через Read()" << endl;
    try {
        Triangle t6;
        t6.Read();
        cout << "Результат Read(): " << t6 << endl;
    } catch (const exception& ex) {
        cout << "Помилка під час Read(): " << ex.what() << endl;
        std::cin.clear();
    }

    printSeparator();
    cout << "Опрацювання винятків трьома способами" << endl;

    try {
        t2.setFirst(-10.0);
    } catch (invalid_argument ex) {
        cout << "1) Стандартний виняток, передача/перехоплення за значенням: "
             << ex.what() << endl;
    }

    try {
        t2.setSecond(-20.0);
    } catch (const logic_error& ex) {
        cout << "2) Виняток-нащадок від стандартного, перехоплення за посиланням: "
             << ex.what() << endl;
    }

    try {
        Triangle invalidTriangle;
        cout << "Спроба обчислити гіпотенузу для неініціалізованого об'єкта..." << endl;
        cout << invalidTriangle.hypotenuse() << endl;
    } catch (TriangleStateException* ex) {
        cout << "3) Власний виняток, перехоплення за вказівником: "
             << ex->what() << endl;
        delete ex;
    }

    printSeparator();
    cout << "Демонстрація std::bad_exception" << endl;
    try {
        demonstrateBadException();
    } catch (const bad_exception& ex) {
        cout << "Перехоплено std::bad_exception: " << ex.what() << endl;
    }

    printSeparator();
    cout << "Програму завершено успішно." << endl;
    return 0;
}
