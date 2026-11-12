#include <iostream>
#include <vector>
#include <cmath>
using namespace std;

struct Pose { long long x, y; int k; };

Pose tourner(Pose p) {
    if (p.k == 0) return p;
    if (p.k == 1) return {-p.y, p.x, 0};
    if (p.k == 2) return {-p.x, -p.y, 0};
    return {p.y, -p.x, 0};
}

Pose composer(Pose a, Pose b) {
    Pose r = tourner({b.x, b.y, a.k});
    return {a.x + r.x, a.y + r.y, (a.k + b.k) % 4};
}

Pose inverse(Pose a) {
    int k = (4 - a.k) % 4;
    Pose p = tourner({-a.x, -a.y, k});
    return {p.x, p.y, k};
}

int main() {
    int M, T;
    cin >> M >> T;
    vector<Pose> objets(M);
    for (auto &p : objets) cin >> p.x >> p.y >> p.k;

    bool tenu = false, precedent = false;
    int objetTenu = -1, saisies = 0, ratees = 0;
    Pose attache{0,0,0};

    for (int t = 1; t <= T; ++t) {
        Pose paume;
        int b;
        cin >> paume.x >> paume.y >> paume.k >> b;
        if (b == 1 && !precedent) {
            int meilleur = -1;
            long long distance = 22501;
            for (int j = 0; j < M; ++j) {
                long long dx = objets[j].x - paume.x;
                long long dy = objets[j].y - paume.y;
                long long d = dx * dx + dy * dy;
                if (d <= 22500 && (meilleur == -1 || d < distance)) {
                    meilleur = j;
                    distance = d;
                }
            }
            if (meilleur >= 0) {
                objetTenu = meilleur;
                attache = composer(inverse(paume), objets[meilleur]);
                tenu = true;
                ++saisies;
            } else {
                ++ratees;
            }
        }
        if (b == 0 && precedent) {
            tenu = false;
            objetTenu = -1;
        }
        if (tenu) {
            objets[objetTenu] = composer(paume, attache);
            cout << t << " TIENT " << objetTenu + 1 << " "
                 << objets[objetTenu].x << " " << objets[objetTenu].y
                 << " " << objets[objetTenu].k << "\n";
        } else {
            cout << t << " LIBRE\n";
        }
        precedent = (b == 1);
    }

    cout << "SAISIES " << saisies << "\n";
    cout << "RATEES " << ratees << "\n";
    for (int i = 0; i < M; ++i)
        cout << "OBJET " << i + 1 << " " << objets[i].x << " "
             << objets[i].y << " " << objets[i].k << "\n";
    return 0;
}
