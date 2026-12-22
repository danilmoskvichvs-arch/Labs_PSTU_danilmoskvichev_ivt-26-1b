#include <iostream>
#include <limits>
#include <cstdlib>
#include <ctime>

using namespace std;

void createMatrix(int**& a, int& n, int& m)
{
    cout << "Введите количество строк: ";
    cin >> n;
    cout << "Введите количество столбцов: ";
    cin >> m;

    a = new int*[n];
    for (int i = 0; i < n; i++)
    {
        a[i] = new int[m];
        for (int j = 0; j < m; j++)
            a[i][j] = rand() % 100;
    }
}

void printMatrix(int** a, int n, int m)
{
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < m; j++)
            cout << a[i][j] << "\t";
        cout << endl;
    }
}

void deleteRowCol(int**& a, int& n, int& m)
{
    int maxI = 0, maxJ = 0;

    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++)
            if (a[i][j] > a[maxI][maxJ])
            {
                maxI = i;
                maxJ = j;
            }

    cout << "\nМаксимальный элемент: " << a[maxI][maxJ]
         << " (строка " << maxI + 1 << ", столбец " << maxJ + 1 << ")\n";

    int** b = new int*[n - 1];
    for (int i = 0, ii = 0; i < n; i++)
    {
        if (i == maxI) continue;
        b[ii] = new int[m - 1];
        for (int j = 0, jj = 0; j < m; j++)
        {
            if (j == maxJ) continue;
            b[ii][jj] = a[i][j];
            jj++;
        }
        ii++;
    }

    for (int i = 0; i < n; i++)
        delete[] a[i];
    delete[] a;

    a = b;
    n--;
    m--;
}

void deleteMatrix(int**& a, int n)
{
    for (int i = 0; i < n; i++)
        delete[] a[i];
    delete[] a;
    a = nullptr;
}

int main()
{
    srand(time(0));

    int** a = nullptr;
    int n, m;

    createMatrix(a, n, m);

    cout << "\nИсходная матрица:\n";
    printMatrix(a, n, m);

    deleteRowCol(a, n, m);

    cout << "\nМатрица после удаления строки и столбца:\n";
    printMatrix(a, n, m);

    deleteMatrix(a, n);

    return 0;
}
