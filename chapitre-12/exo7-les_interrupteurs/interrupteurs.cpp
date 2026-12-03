#include <algorithm>
#include <iostream>
#include <string>
#include <vector>
using namespace std;

struct Poste {
    string nom;
    long long cout_us;
};

int main() {
    long long tout = 0;
    int n = 0;
    cin >> tout >> n;

    vector<Poste> postes(n);
    long long total = 0;
    for (int i = 0; i < n; i++) {
        long long t = 0;
        cin >> postes[i].nom >> t;
        postes[i].cout_us = tout - t;
        total += postes[i].cout_us;
    }

    stable_sort(postes.begin(), postes.end(), [](const Poste &a, const Poste &b) {
        return a.cout_us > b.cout_us;
    });

    for (int i = 0; i < n; i++) {
        cout << i + 1 << " " << postes[i].nom << " " << postes[i].cout_us << "\n";
    }
    cout << "TOTAL " << total << "\n";
    cout << "RESTE " << tout - total << "\n";
    return 0;
}
