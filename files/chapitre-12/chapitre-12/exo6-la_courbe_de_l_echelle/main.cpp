#include <iostream>
#include <string>
using namespace std;

int main() {
    string type;
    long long x = 0, hauteur = 0;
    cin >> type >> x >> hauteur;

    long long largeur = type == "CASQUE" ? x : x / 2;

    long long a = 0, b = 0, budget = 0;
    cin >> a >> b >> budget;

    int n = 0;
    cin >> n;

    cout << "RECOMMANDE " << largeur << " " << hauteur << "\n";

    long long meilleure = -1;
    for (int i = 0; i < n; i++) {
        long long s = 0;
        cin >> s;
        if (s < 20) s = 20;
        if (s > 200) s = 200;

        long long w = largeur * s / 100;
        long long h = hauteur * s / 100;
        if (w < 64) w = 64;
        if (h < 64) h = 64;

        long long p = w * h;
        long long gpu = a + b * p / 1000000;
        bool ok = gpu <= budget;
        if (ok && s > meilleure) {
            meilleure = s;
        }

        cout << s << " " << w << " " << h << " " << p << " " << gpu << (ok ? " OK" : " TROP") << "\n";
    }

    if (meilleure < 0) {
        cout << "MEILLEURE AUCUNE\n";
    } else {
        cout << "MEILLEURE " << meilleure << "\n";
    }
    return 0;
}
