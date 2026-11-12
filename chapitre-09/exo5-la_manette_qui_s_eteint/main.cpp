#include <iostream>
#include <string>
using namespace std;

int main() {
    int T;
    cin >> T;
    string s;
    if (T > 0) cin >> s;

    bool avec = false, sans = false, tombe = false;
    int precedent = 0, prisesAvec = 0, prisesSans = 0;
    int chutes = 0, coinces = 0, differences = 0;

    for (int i = 0; i < T; ++i) {
        int active = (s[i] == 'x') ? 0 : 1;
        int current = (s[i] == '1') ? 1 : 0;
        int changed = (current != precedent);
        precedent = current;

        if (active) {
            if (current && changed) {
                avec = true;
                ++prisesAvec;
            } else if (!current && changed) {
                avec = false;
            }
        }

        if (!tombe) {
            if (current && changed) {
                sans = true;
                ++prisesSans;
            } else if (!current && changed) {
                sans = false;
                if (!active && sans == false) {
                    tombe = true;
                    ++chutes;
                }
            }
        }

        if (s[i] == '0' && avec) ++coinces;
        if (avec != sans) ++differences;

        cout << i + 1 << " " << (avec ? "TENU" : "LIBRE")
             << " " << (sans ? "TENU" : "LIBRE") << "\n";
    }

    cout << "PRISES AVEC " << prisesAvec << "\n";
    cout << "PRISES SANS " << prisesSans << "\n";
    cout << "CHUTES SANS " << chutes << "\n";
    cout << "COINCES AVEC " << coinces << "\n";
    cout << "DIFFERENCES " << differences << "\n";
    return 0;
}
