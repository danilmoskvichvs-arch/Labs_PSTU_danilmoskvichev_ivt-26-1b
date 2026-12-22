
#include <iostream>
#include <stdlib.h>
#include <ctime>  
using namespace std;
int main()
{
    srand(time(NULL));
    int arr[20];
    int n = 10;
    int K;
    for(int i = 0; i < n; i++)
    {
        arr[i] = rand() % 100;
    }
    cout << "Кольцо: ";
    for(int i = 0; i < n; i++)
    {
        cout << arr[i] << " ";
    }
    cout << endl;

    cout << "Введите K: ";
    cin >> K;
    cout << "Влево от K: ";
    for(int cnt = 0; cnt < n; cnt++)
    {
        int idx = ((K - cnt) % n + n) % n;
        cout << arr[idx] << " ";
    }
    cout << endl;
    for(int i = 0; i < n - 1; i++)
    {
        arr[i] = arr[i + 1];
    }
    n--;
    n--;
    int newK = (K - 1 + n) % n;
    cout << "Кольцо после удаления: ";
    for(int i = 0; i < n; i++)
    {
        cout << arr[i] << " ";
    }
    cout << endl;

    cout << "Вправо от K: ";
    for(int cnt = 0; cnt < n; cnt++)
    {
        int idx = (newK + cnt) % n;
        cout << arr[idx] << " ";
    }
    cout << endl;
    return 0;
}
