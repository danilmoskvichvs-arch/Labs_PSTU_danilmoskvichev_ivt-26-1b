
#include <iostream>
#include <math.h>
using namespace std;
int main() {
    double a = 1000;
    double b = 0.0001;
    double c= (pow(a+b,3));
    double d = (pow(a,3));
    double f = (3*a*(pow(b,2)));
    double e = (pow(b,3));
    double x = (3*(pow(a,2))*b);
    cout<<(c - d)/(f + e + x);
}
int main() {
    int m = 10;
    int n = 5;
    cout << n ++ - m << endl; 
    cout <<( m -- > n) << endl;
    cout << ( n -- < m) <<endl;
}
