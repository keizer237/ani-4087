#include <iostream>
#include <algorithm>
#include <cstdint>
using namespace std;

int main() {
    int N;
    cin >> N;
    long long bonnes = 0, longues = 0, muettes = 0;
    long long temps = 0;

    for (int i = 1; i <= N; ++i) {
        long long a, d, f;
        cin >> a >> d >> f;
        long long A = max(0LL, min(100LL, a));
        string D = (d > 0) ? to_string(d) : "MIN";
        string F = (f > 0) ? to_string(f) : "DEFAUT";
        if (d > 0) temps += d;

        string verdict;
        if (A == 0) {
            verdict = "MUETTE";
            ++muettes;
        } else if (d < 50) {
            verdict = "BREVE";
        } else if (d <= 200) {
            verdict = "BONNE";
            ++bonnes;
        } else {
            verdict = "LONGUE";
            ++longues;
        }
        cout << i << " " << A << " " << D << " " << F << " " << verdict << "\n";
    }

    cout << "BONNES " << bonnes << "\n";
    cout << "LONGUES " << longues << "\n";
    cout << "MUETTES " << muettes << "\n";
    cout << "TEMPS " << temps << "\n";
    return 0;
}
