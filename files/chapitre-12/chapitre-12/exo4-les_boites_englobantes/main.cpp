#include <iostream>
#include <vector>
using namespace std;

struct Objet {
    long long x, z, hx, hz;
};

bool Elimine(const Objet &objet, bool oubli, long long cx, long long cz, int k, long long fond) {
    long long centreX = oubli ? 0 : objet.x;
    long long centreZ = oubli ? 0 : objet.z;
    long long signes[2] = {-1, 1};
    int dehorsDroite = 0;
    int dehorsGauche = 0;
    int dehorsFond = 0;

    for (long long sx : signes) {
        for (long long sz : signes) {
            long long x = centreX + sx * objet.hx - cx;
            long long z = centreZ + sz * objet.hz - cz;
            long long rx = x, rz = z;
            if (k == 1) { rx = z; rz = -x; }
            if (k == 2) { rx = -x; rz = -z; }
            if (k == 3) { rx = -z; rz = x; }

            if (rx + rz > 0) dehorsDroite++;
            if (rz - rx > 0) dehorsGauche++;
            if (rz < -fond) dehorsFond++;
        }
    }
    return dehorsDroite == 4 || dehorsGauche == 4 || dehorsFond == 4;
}

int main() {
    long long fond = 0;
    int v = 0;
    cin >> fond >> v;

    vector<long long> camX(v), camZ(v);
    vector<int> camK(v);
    for (int j = 0; j < v; j++) {
        cin >> camX[j] >> camZ[j] >> camK[j];
    }

    int n = 0;
    cin >> n;
    vector<Objet> objets(n);
    for (int i = 0; i < n; i++) {
        cin >> objets[i].x >> objets[i].z >> objets[i].hx >> objets[i].hz;
    }

    if (v == 0) {
        cout << "AUCUNE VUE\n";
        return 0;
    }

    for (int j = 0; j < v; j++) {
        int elimines[2] = {0, 0};
        for (int i = 0; i < n; i++) {
            for (int mode = 0; mode < 2; mode++) {
                if (Elimine(objets[i], mode == 1, camX[j], camZ[j], camK[j], fond)) {
                    elimines[mode]++;
                }
            }
        }
        cout << "VUE " << j + 1 << " JUSTE ELIMINES " << elimines[0] << " DESSINES " << n - elimines[0] << "\n";
        cout << "VUE " << j + 1 << " OUBLI ELIMINES " << elimines[1] << " DESSINES " << n - elimines[1] << "\n";
    }
    return 0;
}
