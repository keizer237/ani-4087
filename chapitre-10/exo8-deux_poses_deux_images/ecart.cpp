#include <iostream>
#include <cmath>
#include <algorithm>
using namespace std;

int main() {
    long long n, d;
    cin >> n >> d;
    long long sommeP = 0, sommeA = 0;
    for (long long i = 1; i <= n; ++i) {
        long long x1, z1, a1, x2, z2, a2;
        cin >> x1 >> z1 >> a1 >> x2 >> z2 >> a2;
        long long p = llround(sqrt((long double)(x2-x1)*(x2-x1) + (long double)(z2-z1)*(z2-z1)));
        long long a = llabs(a2-a1);
        cout << i << " POSITION " << p << " ANGLE " << a << "\n";
        sommeP += p;
        sommeA += a;
    }
    if (n == 0 || d == 0) {
        cout << "AUCUNE\n";
    } else {
        cout << "MOYENNE POSITION " << sommeP/n << "\n";
        cout << "MOYENNE ANGLE " << sommeA/n << "\n";
        cout << "VITESSE " << sommeA/(n*d) << "\n";
    }
}
