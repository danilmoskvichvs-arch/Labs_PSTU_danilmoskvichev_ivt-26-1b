#include <iostream>
#include <cstdarg>
#include <cmath>
using namespace std;
void octToDec(int n, ...)
{
    va_list args;
    va_start(args, n);
    for (int i = 0; i < n; i++)
    {
        int oct = va_arg(args, int);
        int dec = 0, base = 1, temp = oct;
        while (temp > 0)
        {
            int digit = temp % 10;
            dec += digit * base;
            base *= 8;
            temp /= 10;
        }
        cout << "Восьмеричное " << oct
             << " -> десятичное " << dec << endl;
    }
    va_end(args);
}
int main()
{
    system("chcp 65001 > nul");
    cout << "Перевод чисел из восьмеричной в десятичную:" << endl;
    octToDec(5, 10, 17, 77, 100, 1234);
    return 0;
}
