#include <algorithm>
#include <iostream>
#include <string>
#include <vector>
using namespace std;

int main() {
    int n = 0;
    cin >> n;

    if (n == 0) {
        cout << "AUCUNE MESURE\n";
        return 0;
    }

    vector<vector<long long>> colonnes(5, vector<long long>(n));
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < 5; j++) {
            cin >> colonnes[j][i];
        }
    }

    string noms[5] = {"GPU", "CPU", "ORDRES", "ELIMINES", "LOTS"};
    long long medianes[5];

    for (int j = 0; j < 5; j++) {
        sort(colonnes[j].begin(), colonnes[j].end());
        medianes[j] = colonnes[j][(n - 1) / 2];
        cout << noms[j] << " MEDIANE " << medianes[j] << " MAX " << colonnes[j][n - 1] << "\n";
    }

    if (medianes[0] > medianes[1]) {
        cout << "LIMITE CARTE\n";
    } else if (medianes[1] > medianes[0]) {
        cout << "LIMITE PROCESSEUR\n";
    } else {
        cout << "LIMITE EGALITE\n";
    }
    return 0;
}
