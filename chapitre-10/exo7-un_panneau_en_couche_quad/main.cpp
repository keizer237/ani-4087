#include <iostream>
#include <string>
#include <cmath>
using namespace std;

struct Pose { long long x, y, z; int k; };

void tourner(long long &x, long long &z, int k) {
    long long a = x, b = z;
    if (k == 1) { x = b; z = -a; }
    if (k == 2) { x = -a; z = -b; }
    if (k == 3) { x = -b; z = a; }
}

int main() {
    Pose ancre;
    long long ex, ey, ez;
    int n;
    cin >> ancre.x >> ancre.y >> ancre.z >> ancre.k;
    cin >> ex >> ey >> ez >> n;
    for (int i = 1; i <= n; ++i) {
        char espace;
        Pose p;
        long long w, h;
        cin >> espace >> p.x >> p.y >> p.z >> p.k >> w >> h;
        if (espace == 'L' || espace == '-') {
            tourner(p.x, p.z, ancre.k);
            p.x += ancre.x; p.y += ancre.y; p.z += ancre.z;
            p.k = (p.k + ancre.k) % 4;
        }
        cout << "PANNEAU " << i << " " << (espace == 'S' ? "STAGE" : "LOCAL") << "\n";
        long long xs[4] = {-w/2, w/2, w/2, -w/2};
        long long ys[4] = {-h/2, -h/2, h/2, h/2};
        for (int j = 0; j < 4; ++j) {
            long long x = xs[j], z = 0;
            tourner(x, z, p.k);
            cout << p.x + x << " " << p.y + ys[j] << " " << p.z + z << "\n";
        }
        long long dx = p.x - ex, dy = p.y - ey, dz = p.z - ez;
        cout << "DISTANCE " << llround(sqrt((long double)dx*dx + (long double)dy*dy + (long double)dz*dz)) << "\n";
    }
    cout << "PANNEAUX " << n << "\n";
}
