
#include <iostream>
#include <cmath>
using namespace std;

long long factorial(int n) {
    if (n <= 1)
        return 1;
    
    long long result = 1;
    for (int i = 2; i <= n; ++i)
        result *= i;
    
    return result;
}

int main() {
    double epsilon = 1e-4, sum = 0.0;
    int n = 1;

    while(true) {
        double term = pow(factorial(n), 2) / pow(2, n * n);
        
        if(term < epsilon) break;
        
        sum += term;
        n++;
    }

    cout << "Сумма ряда с точностью ε=10^-4 равна: " << sum << endl;
    return 0;
}
