#include <algorithm>
#include <iostream>
#include <string>
#include <vector>
using namespace std;

long long Mediane(vector<long long> valeurs) {
    sort(valeurs.begin(), valeurs.end());
    return valeurs[(valeurs.size() - 1) / 2];
}

int main() {
    long long budget = 0;
    int r = 0;
    cin >> budget >> r;

    if (r == 0) {
        cout << "AUCUNE MESURE\n";
        return 0;
    }

    for (int s = 0; s < r; s++) {
        string nom;
        int n = 0;
        cin >> nom >> n;

        vector<long long> g(n), c(n), intervalle(n);
        for (int i = 0; i < n; i++) {
            cin >> g[i] >> c[i] >> intervalle[i];
        }

        long long mg = Mediane(g);
        long long mc = Mediane(c);
        long long mi = Mediane(intervalle);
        long long cadence = 1000000 / mi;

        bool grandG = 2 * mg > budget;
        bool grandC = 2 * mc > budget;

        string verdict;
        if (grandG && grandC) {
            verdict = "LES_DEUX";
        } else if (grandG) {
            verdict = "CARTE";
        } else if (grandC) {
            verdict = "PROCESSEUR";
        } else if (mi > budget) {
            verdict = "ATTENTE";
        } else {
            verdict = "DANS_LE_BUDGET";
        }

        cout << nom << " GPU " << mg << " CPU " << mc << " INTERVALLE " << mi << " CADENCE " << cadence << " " << verdict << "\n";
    }
    return 0;
}
