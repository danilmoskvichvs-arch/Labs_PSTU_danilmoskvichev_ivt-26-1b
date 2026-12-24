#include <iostream>
#include <clocale>
#include <cmath>
#include <cstring>
#include <iomanip>

using namespace std;

// ============================================================
// ЗАДАНИЕ 1. Функция с умалчиваемыми параметрами
// ============================================================

struct Student {
    char surname[50];
    char name[50];
    double rating;
};

void printStudent(const char* surname = "Иванов",
                  const char* name = "Иван",
                  double rating = 4.5) {
    cout << "Фамилия: " << surname
         << " | Имя: " << name
         << " | Рейтинг: " << rating << endl;
}

void printStudent(const Student& s) {
    cout << "Фамилия: " << s.surname
         << " | Имя: " << s.name
         << " | Рейтинг: " << s.rating << endl;
}

// ============================================================
// ЗАДАНИЕ 2. Функция с переменным числом параметров
// ============================================================

double maxEvenPositions(double first, ...) {
    double* p = &first;
    double maxVal = -1e300;
    bool found = false;
    int position = 1;

    if (first != 0.0) {
        position++;
        p++;
    }

    while (*p != 0.0) {
        if (position % 2 == 0) {
            if (!found || *p > maxVal) {
                maxVal = *p;
                found = true;
            }
        }
        position++;
        p++;
    }

    return found ? maxVal : 0.0;
}

// ============================================================
// ЗАДАНИЕ 3. Перегруженные функции
// ============================================================

double averageArray(char* arr, int size) {
    if (size <= 0) return 0.0;
    double sum = 0.0;
    for (int i = 0; i < size; i++) sum += arr[i];
    return sum / size;
}

double averageArray(int* arr, int size) {
    if (size <= 0) return 0.0;
    double sum = 0.0;
    for (int i = 0; i < size; i++) sum += arr[i];
    return sum / size;
}

double averageArray(double* arr, int size) {
    if (size <= 0) return 0.0;
    double sum = 0.0;
    for (int i = 0; i < size; i++) sum += arr[i];
    return sum / size;
}

// ============================================================
// ЗАДАНИЕ 4. Шаблон функции
// ============================================================

template <class T>
double averageArrayTemplate(T* arr, int size) {
    if (size <= 0) return 0.0;
    double sum = 0.0;
    for (int i = 0; i < size; i++) sum += arr[i];
    return sum / size;
}

// ============================================================
// ЗАДАНИЕ 5. Метод половинного деления
// ============================================================

double f(double x) {
    return 3.0 * x - 4.0 * log(x) - 5.0;
}

double bisectionMethod(double (*func)(double), double a, double b, double eps) {
    double fa = (*func)(a);
    double fb = (*func)(b);

    if (fa * fb > 0) {
        cout << "Ошибка: на концах отрезка функция одного знака!" << endl;
        return a;
    }

    int iter = 0;
    double x;
    while (fabs(b - a) > eps) {
        x = (a + b) / 2.0;
        double fx = (*func)(x);
        iter++;
        cout << "Итерация " << setw(2) << iter
             << " | a = " << fixed << setprecision(6) << a
             << " | b = " << b
             << " | x = " << x
             << " | f(x) = " << fx
             << " | b-a = " << fabs(b - a) << endl;

        if (fa * fx < 0) {
            b = x;
            fb = fx;
        } else {
            a = x;
            fa = fx;
        }
        if (iter > 1000) {
            cout << "Превышено число итераций!" << endl;
            break;
        }
    }
    return (a + b) / 2.0;
}

// ============================================================
// main()
// ============================================================

int main() {
    setlocale(LC_ALL, ".UTF8");

    cout << "============================================" << endl;
    cout << "ЗАДАНИЕ 1. Функция с умалчиваемыми параметрами" << endl;
    cout << "============================================" << endl;

    cout << "\n1) Все параметры опущены:" << endl;
    printStudent();

    cout << "\n2) Все параметры заданы явно:" << endl;
    printStudent("Петров", "Пётр", 4.8);

    cout << "\n3) Часть параметров задана явно:" << endl;
    printStudent("Сидоров", "Сидор");

    cout << "\n4) Через структуру Student:" << endl;
    Student s = {"Кузнецов", "Алексей", 4.9};
    printStudent(s);

    cout << "\n============================================" << endl;
    cout << "ЗАДАНИЕ 2. Функция с переменным числом параметров" << endl;
    cout << "============================================" << endl;

    cout << "\nСписок: 2, 7, 4, 9, 6, 0" << endl;
    cout << "Максимум на чётных местах: "
         << maxEvenPositions(2.0, 7.0, 4.0, 9.0, 6.0, 0.0) << endl;

    cout << "\nСписок: 10, 20, 30, 40, 50, 0" << endl;
    cout << "Максимум на чётных местах: "
         << maxEvenPositions(10.0, 20.0, 30.0, 40.0, 50.0, 0.0) << endl;

    cout << "\nСписок: 5, 0" << endl;
    cout << "Максимум на чётных местах: "
         << maxEvenPositions(5.0, 0.0) << endl;

    cout << "\n============================================" << endl;
    cout << "ЗАДАНИЕ 3. Перегруженные функции" << endl;
    cout << "============================================" << endl;

    int sizeC = 5;
    char arrC[sizeC] = {'a', 'b', 'c', 'd', 'e'};
    cout << "\nМассив char: ";
    for (int i = 0; i < sizeC; i++) cout << arrC[i] << " ";
    cout << "\nСреднее арифметическое: " << averageArray(arrC, sizeC) << endl;

    int sizeI = 5;
    int arrI[sizeI] = {10, 20, 30, 40, 50};
    cout << "\nМассив int: ";
    for (int i = 0; i < sizeI; i++) cout << arrI[i] << " ";
    cout << "\nСреднее арифметическое: " << averageArray(arrI, sizeI) << endl;

    int sizeD = 5;
    double arrD[sizeD] = {1.1, 2.2, 3.3, 4.4, 5.5};
    cout << "\nМассив double: ";
    for (int i = 0; i < sizeD; i++) cout << arrD[i] << " ";
    cout << "\nСреднее арифметическое: " << averageArray(arrD, sizeD) << endl;

    cout << "\n============================================" << endl;
    cout << "ЗАДАНИЕ 4. Шаблон функции" << endl;
    cout << "============================================" << endl;

    cout << "\nШаблон char: ";
    for (int i = 0; i < sizeC; i++) cout << arrC[i] << " ";
    cout << "\nСреднее арифметическое: " << averageArrayTemplate(arrC, sizeC) << endl;

    cout << "\nШаблон int: ";
    for (int i = 0; i < sizeI; i++) cout << arrI[i] << " ";
    cout << "\nСреднее арифметическое: " << averageArrayTemplate(arrI, sizeI) << endl;

    cout << "\nШаблон double: ";
    for (int i = 0; i < sizeD; i++) cout << arrD[i] << " ";
    cout << "\nСреднее арифметическое: " << averageArrayTemplate(arrD, sizeD) << endl;

    cout << "\n============================================" << endl;
    cout << "ЗАДАНИЕ 5. Метод половинного деления" << endl;
    cout << "Уравнение: 3x - 4ln x - 5 = 0" << endl;
    cout << "Отрезок: [2; 4], точное значение: 3,2300" << endl;
    cout << "============================================" << endl;

    double a = 2.0, b = 4.0;
    double eps = 0.0001;

    cout << "\nПроверка знаков на концах отрезка:" << endl;
    cout << "  f(2) = " << f(2.0) << " ( < 0)" << endl;
    cout << "  f(4) = " << f(4.0) << " ( > 0)" << endl;
    cout << "  f(2)*f(4) < 0 — корень существует" << endl;

    cout << "\nХод итераций:" << endl;
    double kor = bisectionMethod(f, a, b, eps);

    cout << "\nРезультат:" << endl;
    cout << "  Приближённый корень: " << fixed << setprecision(6) << kor << endl;
    cout << "  Точное значение:     3.230000" << endl;
    cout << "  Погрешность:         " << fabs(kor - 3.2300) << endl;

    return 0;
}
