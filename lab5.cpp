#include <iostream>
using namespace std;
const int MAX = 100;
int main()
{
    system("chcp 65001 > nul");
    int n;
    int a[MAX][MAX];
    cout << "Введите размер матрицы n: ";
    cin >> n;
    if (n < 1 || n > MAX)
    {
        cout << "Ошибка! Неправильный размер.";
        return 1;
    }
    cout << "Введите элементы матрицы:" << endl;
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            cin >> a[i][j];
    int maxSum = 0;
    bool first = true;
    for (int j = 0; j < n - 1; j++)
    {
        int sum = 0;
        int limit = n - (j + 1);
        for (int i = 0; i < limit; i++)
            sum += a[i][j];
        cout << "Сумма столбца " << j << " = " << sum << endl;
        if (first || sum > maxSum)
        {
            maxSum = sum;
            first = false;
        }
    }
    cout << "Максимальная сумма: " << maxSum << endl;
    return 0;
}
