#include <iostream>
#include <cstdio>
#include <cstring>
#include <limits>

using namespace std;

struct Car
{
    char mark[50];
    int year;
    long long price;
    char color[30];
};

void inputCar(Car &c)
{
    cout << "Марка: ";
    cin.getline(c.mark, 50);

    cout << "Год выпуска: ";
    cin >> c.year;

    cout << "Цена: ";
    cin >> c.price;

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    cout << "Цвет: ";
    cin.getline(c.color, 30);
}

void createFile()
{
    FILE *f;
    Car c;
    int n;

    cout << "Введите количество автомобилей (не менее 1): ";
    cin >> n;

    if (n < 1)
    {
        cout << "Количество должно быть не меньше 1!\n";
        return;
    }

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    f = fopen("car.dat", "wb");

    if (f == NULL)
    {
        cout << "Ошибка открытия файла!\n";
        return;
    }

    for (int i = 0; i < n; i++)
    {
        cout << "\nАвтомобиль №" << i + 1 << endl;
        inputCar(c);

        if (fwrite(&c, sizeof(Car), 1, f) != 1)
        {
            cout << "Ошибка записи!\n";
            fclose(f);
            return;
        }
    }

    fclose(f);
    cout << "\nФайл успешно создан!\n";
}

void printFile()
{
    FILE *f;
    Car c;
    int i = 1;

    f = fopen("car.dat", "rb");

    if (f == NULL)
    {
        cout << "Ошибка открытия файла!\n";
        return;
    }

    cout << "\nСписок автомобилей:\n";

    while (fread(&c, sizeof(Car), 1, f) == 1)
    {
        cout << "\nАвтомобиль №" << i << endl;
        cout << "Марка: " << c.mark << endl;
        cout << "Год выпуска: " << c.year << endl;
        cout << "Цена: " << c.price << endl;
        cout << "Цвет: " << c.color << endl;
        i++;
    }

    fclose(f);
}

bool findForDelete(Car c, int year)
{
    if (c.year < year)
        return true;
    return false;
}

void deleteCars()
{
    FILE *f;
    FILE *temp;
    Car c;
    int year;
    int deleted = 0;

    cout << "Введите год выпуска: ";
    cin >> year;

    f = fopen("car.dat", "rb");
    if (f == NULL)
    {
        cout << "Ошибка открытия исходного файла!\n";
        return;
    }

    temp = fopen("temp.dat", "wb");
    if (temp == NULL)
    {
        cout << "Ошибка открытия временного файла!\n";
        fclose(f);
        return;
    }

    while (fread(&c, sizeof(Car), 1, f) == 1)
    {
        if (findForDelete(c, year))
            deleted++;
        else
            fwrite(&c, sizeof(Car), 1, temp);
    }

    fclose(f);
    fclose(temp);

    remove("car.dat");
    rename("temp.dat", "car.dat");

    cout << "Удалено автомобилей: " << deleted << endl;
}

void addCarToStart()
{
    FILE *f;
    FILE *temp;
    Car c;
    Car newC;

    f = fopen("car.dat", "rb");
    if (f == NULL)
    {
        cout << "Ошибка открытия файла!\n";
        return;
    }

    temp = fopen("temp.dat", "wb");
    if (temp == NULL)
    {
        cout << "Ошибка открытия временного файла!\n";
        fclose(f);
        return;
    }

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    cout << "\nВведите новый автомобиль:\n";
    inputCar(newC);
    fwrite(&newC, sizeof(Car), 1, temp);

    while (fread(&c, sizeof(Car), 1, f) == 1)
        fwrite(&c, sizeof(Car), 1, temp);

    fclose(f);
    fclose(temp);

    remove("car.dat");
    rename("temp.dat", "car.dat");

    cout << "\nАвтомобиль добавлен в начало файла!\n";
}

int main()
{
    int choice;

    do
    {
        cout << "\n===== МЕНЮ =====\n";
        cout << "1. Создать файл\n";
        cout << "2. Вывести файл\n";
        cout << "3. Удалить автомобили\n";
        cout << "4. Добавить автомобиль в начало\n";
        cout << "0. Выход\n";
        cout << "Ваш выбор: ";

        cin >> choice;

        switch (choice)
        {
        case 1:
            createFile();
            break;
        case 2:
            printFile();
            break;
        case 3:
            deleteCars();
            break;
        case 4:
            addCarToStart();
            break;
        case 0:
            cout << "Выход...\n";
            break;
        default:
            cout << "Неправильный выбор!\n";
        }

    } while (choice != 0);

    return 0;
}
