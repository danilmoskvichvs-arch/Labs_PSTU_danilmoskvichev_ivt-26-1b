#include <iostream>
#include <cmath>
using namespace std;

int power(int a, int n)
{
    int r = 1;
    for (int i = 0; i < n; i++)
        r *= a;
    return r;
}

long power(long a, int n)
{
    long r = 1;
    for (int i = 0; i < n; i++)
        r *= a;
    return r;
}

double power(double a, int n)
{
    double r = 1;
    for (int i = 0; i < n; i++)
        r *= a;
    return r;
}

float power(float a, int n)
{
    float r = 1;
    for (int i = 0; i < n; i++)
        r *= a;
    return r;
}

double root(int a, int n)
{
    return pow((double)a, 1.0 / n);
}

double root(long a, int n)
{
    return pow((double)a, 1.0 / n);
}

double root(double a, int n)
{
    return pow(a, 1.0 / n);
}

double root(float a, int n)
{
    return pow((double)a, 1.0 / n);
}

int main()
{
    system("chcp 65001 > nul");

    int x = 2;
    long y = 3L;
    double z = 2.5;
    float w = 1.5f;

    int a = 32;
    long b = 81L;
    double c = 27.0;
    float d = 16.0f;

    int n1 = 5;
    int n2 = 4;
    int n3 = 3;
    int n4 = 2;

    cout << "int:    " << x << "^" << n1 << " = " << power(x, n1) << endl;
    cout << "long:   " << y << "^" << n2 << " = " << power(y, n2) << endl;
    cout << "double: " << z << "^" << n3 << " = " << power(z, n3) << endl;
    cout << "float:  " << w << "^" << n4 << " = " << power(w, n4) << endl;

    cout << endl;

    cout << "root int:    " << a << " -> " << root(a, n1) << endl;
    cout << "root long:   " << b << " -> " << root(b, n2) << endl;
    cout << "root double: " << c << " -> " << root(c, n3) << endl;
    cout << "root float:  " << d << " -> " << root(d, n4) << endl;

    return 0;
}
