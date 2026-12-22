#include <iostream>
#include <cmath>
using namespace std;
int main()
{
    double a = 0.1, b = 1.0, x = a;
    double eps = 0.0001, y, SN, SE, term;
    int k = 10, N = 30, n;
    while (x <= b + 1e-9)
    {
        y = ((1 + x * x) / 2.0) * atan(x) - (x / 2.0);
        SN = 0;
        for (n = 1; n <= N; n++)
        {
            term = pow(-1, n + 1) * pow(x, 2 * n + 1) / ((2 * n - 1) * (2 * n + 1));
            SN += term;
        }
        SE = 0;
        n = 1;
        do
        {
            term = pow(-1, n + 1) * pow(x, 2 * n + 1) / ((2 * n - 1) * (2 * n + 1));
            SE += term;
            n++;
        } while (abs(term) > eps);
        cout << "X=" << x << " Y=" << y << " SN=" << SN << " SE=" << SE << endl;
        x += (b - a) / k;
    }
    return 0;
}
