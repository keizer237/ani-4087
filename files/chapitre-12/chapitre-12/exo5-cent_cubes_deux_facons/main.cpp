#include <iostream>
#include <string>
#include <vector>
using namespace std;

struct Groupe {
    string maillage;
    string materiau;
    long long nombre;
};

int main() {
    long long e = 0, m = 0, c = 0;
    cin >> e >> m >> c;

    int n = 0;
    cin >> n;

    vector<Groupe> groupes;
    for (int i = 0; i < n; i++) {
        string maillage, materiau;
        cin >> maillage >> materiau;

        bool trouve = false;
        for (Groupe &g : groupes) {
            if (g.maillage == maillage && g.materiau == materiau) {
                g.nombre++;
                trouve = true;
            }
        }
        if (!trouve) {
            groupes.push_back({maillage, materiau, 1});
        }
    }

    long long paquets = 0;
    if (groupes.empty()) {
        cout << "AUCUN GROUPE\n";
    }
    for (const Groupe &g : groupes) {
        long long k = (g.nombre + m - 1) / m;
        paquets += k;
        cout << "GROUPE " << g.maillage << " " << g.materiau << " " << g.nombre << " ORDRES " << k << "\n";
    }

    long long o1 = e * n;
    long long o2 = e * paquets;
    cout << "UN_PAR_UN " << o1 << " CPU " << o1 * c << "\n";
    cout << "INSTANCIE " << o2 << " CPU " << o2 * c << "\n";
    cout << "GAIN " << o1 * c - o2 * c << "\n";
    return 0;
}
