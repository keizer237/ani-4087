#include <iostream>
#include <string>
using namespace std;

struct Pose {
    long long x, y, z;
    int k;
};

Pose compose(Pose a, Pose p) {
    long long x = p.x, z = p.z;
    if (a.k == 1) { p.x = z; p.z = -x; }
    if (a.k == 2) { p.x = -x; p.z = -z; }
    if (a.k == 3) { p.x = -z; p.z = x; }
    p.x += a.x;
    p.y += a.y;
    p.z += a.z;
    p.k = (a.k + p.k) % 4;
    return p;
}

int main() {
    Pose a;
    cin >> a.x >> a.y >> a.z >> a.k;
    int n, justes = 0, fausses = 0;
    cin >> n;
    for (int i = 1; i <= n; ++i) {
        char d, c;
        Pose p;
        cin >> d >> c >> p.x >> p.y >> p.z >> p.k;
        Pose vrai = d == 'S' ? p : compose(a, p);
        Pose cru = c == 'S' ? p : compose(a, p);
        long long dx = cru.x - vrai.x, dy = cru.y - vrai.y, dz = cru.z - vrai.z;
        int dk = (cru.k - vrai.k + 4) % 4;
        cout << i << " CRU " << cru.x << " " << cru.y << " " << cru.z << " " << cru.k << "\n";
        cout << i << " ECART " << dx << " " << dy << " " << dz << " " << dk << "\n";
        if (dx == 0 && dy == 0 && dz == 0 && dk == 0) ++justes;
        else ++fausses;
    }
    cout << "JUSTES " << justes << "\nFAUSSES " << fausses << "\n";
}
