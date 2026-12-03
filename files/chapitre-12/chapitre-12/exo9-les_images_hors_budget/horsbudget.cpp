#include <algorithm>
#include <iostream>
#include <vector>
using namespace std;

int main() {
    long long budget = 0, largeur = 0;
    int n = 0;
    cin >> budget >> largeur >> n;

    if (n == 0) {
        cout << "AUCUNE IMAGE\n";
        return 0;
    }

    vector<long long> temps(n);
    long long somme = 0;
    for (int i = 0; i < n; i++) {
        cin >> temps[i];
        somme += temps[i];
    }

    vector<long long> tries = temps;
    sort(tries.begin(), tries.end());

    long long hors = 0;
    int serie = 0, meilleureSerie = 0, debutSerie = 0, debutMeilleure = 0;
    for (int i = 0; i < n; i++) {
        if (temps[i] > budget) {
            hors++;
            if (serie == 0) {
                debutSerie = i + 1;
            }
            serie++;
            if (serie > meilleureSerie) {
                meilleureSerie = serie;
                debutMeilleure = debutSerie;
            }
        } else {
            serie = 0;
        }
    }

    cout << "MOYENNE " << somme / n << "\n";
    cout << "MEDIANE " << tries[(n - 1) / 2] << "\n";
    cout << "MAX " << tries[n - 1] << "\n";
    cout << "HORS_BUDGET " << hors << "\n";
    cout << "POUR_MILLE " << hors * 1000 / n << "\n";

    long long maximum = tries[n - 1];
    for (long long a = tries[0] / largeur * largeur; a <= maximum; a += largeur) {
        int compte = 0;
        for (long long t : temps) {
            if (t >= a && t < a + largeur) {
                compte++;
            }
        }
        cout << "HISTO " << a << " " << compte << "\n";
    }

    if (meilleureSerie == 0) {
        cout << "SERIE 0\n";
    } else {
        cout << "SERIE " << meilleureSerie << " DEBUT " << debutMeilleure << "\n";
    }
    return 0;
}
