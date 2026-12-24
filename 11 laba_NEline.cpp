#include <iostream>
#include <cmath>
#include <iomanip>
using namespace std;

void printPoint(double x = 1, double y = 2, double z = 3) {
    cout << "Tochka: (" << x << ", " << y << ", " << z << ")" << endl;
}

double avgEven(int count, ...) {
    int *p = &count;
    double sum = 0;
    int cnt = 0;
    for (int i = 1; i <= count; i++) {
        p++;
        if (i % 2 == 0) {
            sum = sum + (*p);
            cnt++;
        }
    }
    if (cnt == 0) return 0;
    return sum / cnt;
}

int findElem(int arr[], int n, int key) {
    int l = 0, r = n - 1;
    while (l <= r) {
        int m = (l + r) / 2;
        if (arr[m] == key) return m;
        if (arr[m] < key) l = m + 1;
        else r = m - 1;
    }
    return -1;
}

int findElem(double arr[], int n, double key) {
    int l = 0, r = n - 1;
    while (l <= r) {
        int m = (l + r) / 2;
        if (arr[m] == key) return m;
        if (arr[m] < key) l = m + 1;
        else r = m - 1;
    }
    return -1;
}

int findElem(char arr[], int n, char key) {
    int l = 0, r = n - 1;
    while (l <= r) {
        int m = (l + r) / 2;
        if (arr[m] == key) return m;
        if (arr[m] < key) l = m + 1;
        else r = m - 1;
    }
    return -1;
}

template <class T>
int findElemT(T arr[], int n, T key) {
    int l = 0, r = n - 1;
    while (l <= r) {
        int m = (l + r) / 2;
        if (arr[m] == key) return m;
        if (arr[m] < key) l = m + 1;
        else r = m - 1;
    }
    return -1;
}

double F(double x) {
    return x - 1.0 / (3.0 + sin(3.6 * x));
}

double dF(double x) {
    return 1.0 + (3.6 * cos(3.6 * x)) / ((3.0 + sin(3.6 * x)) * (3.0 + sin(3.6 * x)));
}

typedef double (*fptr)(double);

double methodIter(fptr f, double a, double b, double e) {
    cout << "Metod iteracii:" << endl;
    double x = (a + b) / 2;
    double x1;
    int step = 0;
    do {
        x1 = x;
        x = x - 0.5 * f(x);
        step++;
        cout << "  shag " << step << ": x = " << setprecision(6) << x
             << ", |dx| = " << fabs(x - x1) << endl;
    } while (fabs(x - x1) > e && step < 1000);
    return x;
}

double methodNewton(fptr f, fptr df, double a, double b, double e) {
    cout << "Metod N'yutona:" << endl;
    double x = b;
    int step = 0;
    do {
        double xn = x - f(x) / df(x);
        step++;
        cout << "  shag " << step << ": x = " << setprecision(6) << xn
             << ", |f(x)| = " << fabs(f(xn)) << endl;
        x = xn;
    } while (fabs(f(x)) > e && step < 1000);
    return x;
}

double methodHalf(fptr f, double a, double b, double e) {
    cout << "Metod polovinnogo deleniya:" << endl;
    double x;
    int step = 0;
    do {
        x = (a + b) / 2;
        step++;
        cout << "  shag " << step << ": a = " << setprecision(6) << a
             << ", b = " << b << ", x = " << x
             << ", f(x) = " << f(x) << endl;
        if (f(a) * f(x) < 0) b = x;
        else a = x;
    } while (fabs(b - a) > e && step < 1000);
    return x;
}

int main() {
    cout << "ZADANIE 1:" << endl;
    printPoint(10, 20, 30);
    printPoint();
    printPoint(5);
    printPoint(5, 6);
    cout << endl;

    cout << "ZADANIE 2:" << endl;
    cout << avgEven(4, 10, 20, 30, 40) << endl;
    cout << avgEven(6, 1, 2, 3, 4, 5, 6) << endl;
    cout << endl;

    cout << "ZADANIE 3:" << endl;
    int a1[5] = {1, 3, 5, 7, 9};
    double a2[5] = {1.1, 2.2, 3.3, 4.4, 5.5};
    char a3[5] = {'a', 'b', 'c', 'd', 'e'};
    cout << findElem(a1, 5, 5) << endl;
    cout << findElem(a2, 5, 3.3) << endl;
    cout << findElem(a3, 5, 'c') << endl;
    cout << endl;

    cout << "ZADANIE 4:" << endl;
    cout << findElemT(a1, 5, 7) << endl;
    cout << findElemT(a2, 5, 4.4) << endl;
    cout << findElemT(a3, 5, 'd') << endl;
    cout << endl;

    cout << "ZADANIE 5:" << endl;
    cout << "F(x) = x - 1/(3 + sin(3.6*x)) = 0" << endl;
    cout << "Otrezok [0; 0.85], tochnost 0.0001" << endl;
    cout << "F(0) = " << F(0) << endl;
    cout << "F(0.85) = " << F(0.85) << endl;
    cout << endl;

    cout << "Rezultat iteracii: " << methodIter(F, 0.0, 0.85, 0.0001) << endl << endl;
    cout << "Rezultat N'yutona: " << methodNewton(F, dF, 0.0, 0.85, 0.0001) << endl << endl;
    cout << "Rezultat polovinnogo: " << methodHalf(F, 0.0, 0.85, 0.0001) << endl << endl;

    return 0;
}
