#include <iostream>
#include <string>
#include <vector>
using namespace std;

int main() {
    int n = 0;
    cin >> n;

    if (n == 0) {
        cout << "AUCUNE CONFIGURATION\n";
        return 0;
    }

    vector<string> noms(n);
    vector<long long> debits(n);
    int plus = 0;

    for (int i = 0; i < n; i++) {
        long long w = 0, h = 0, y = 0, f = 0;
        cin >> noms[i] >> w >> h >> y >> f;
        debits[i] = w * h * y * f;
        if (debits[i] > debits[plus]) {
            plus = i;
        }
        cout << noms[i] << " DEBIT " << debits[i] << "\n";
    }

    for (int i = 0; i < n; i++) {
        cout << "RAPPORT " << noms[i] << " " << debits[i] * 100 / debits[0] << "\n";
    }
    cout << "PLUS_GOURMAND " << noms[plus] << "\n";
    return 0;
}
