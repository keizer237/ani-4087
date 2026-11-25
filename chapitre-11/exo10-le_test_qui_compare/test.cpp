#include <iostream>
using namespace std;

int main() {
    long long hz = 0, ipd = 0;
    int n = 0;
    cin >> hz >> ipd >> n;

    long long x = 0, y = 0, z = 0, k0 = 0, dk = 0, vx = 0;
    cin >> x >> y >> z >> k0 >> dk >> vx;

    long long periode = 1000000000LL / (hz > 1 ? hz : 72);
    cout << "PERIODE " << periode << "\n";

    long long droiteX[4] = {1, 0, -1, 0};
    long long droiteZ[4] = {0, -1, 0, 1};

    for (int t = 1; t <= n; t++) {
        long long lacet = ((k0 + (t - 1) * dk) % 4 + 4) % 4;
        long long tx = x + (t - 1) * vx;
        long long demi = ipd / 2;

        long long gx = tx - demi * droiteX[lacet];
        long long gz = z - demi * droiteZ[lacet];
        long long dx = tx + demi * droiteX[lacet];
        long long dz = z + demi * droiteZ[lacet];

        cout << t << " G " << gx << " " << y << " " << gz << " D " << dx << " " << y << " " << dz << " I " << t * periode << "\n";
    }
    return 0;
}
