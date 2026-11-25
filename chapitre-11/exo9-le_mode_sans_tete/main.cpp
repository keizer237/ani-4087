#include <iostream>
#include <string>
#include <vector>
using namespace std;

int main() {
    long long hz = 0;
    cin >> hz;
    long long periode = 1000000000LL / (hz > 1 ? hz : 72);

    string mode;
    cin >> mode;
    long long pose[5] = {0, 0, 0, 1700, 0};
    if (mode == "FIXE") {
        for (int i = 0; i < 5; i++) {
            cin >> pose[i];
        }
    }

    int t = 0;
    cin >> t;
    vector<long long> a(t), b(t);
    for (int i = 0; i < t; i++) {
        cin >> a[i];
    }
    for (int i = 0; i < t; i++) {
        cin >> b[i];
    }

    cout << "PERIODE " << periode << "\n";
    cout << "POSE " << pose[0] << " " << pose[1] << " " << pose[2] << " " << pose[3] << " " << pose[4] << "\n";

    int premierBrut = 0;
    int premierRelatif = 0;

    for (int i = 0; i < t; i++) {
        long long predA = a[i] + periode;
        long long predB = b[i] + periode;
        long long brut = predB - predA;
        long long relatif = (b[i] - b[0]) - (a[i] - a[0]);
        long long scripte = (long long)(i + 1) * periode;

        if (brut != 0 && premierBrut == 0) {
            premierBrut = i + 1;
        }
        if (relatif != 0 && premierRelatif == 0) {
            premierRelatif = i + 1;
        }

        cout << i + 1 << " BRUT " << brut << " RELATIF " << relatif << " SCRIPTE " << scripte << "\n";
    }

    if (premierBrut == 0) {
        cout << "BRUT IDENTIQUE\n";
    } else {
        cout << "BRUT DIFFERENT " << premierBrut << "\n";
    }
    if (premierRelatif == 0) {
        cout << "RELATIF IDENTIQUE\n";
    } else {
        cout << "RELATIF DIFFERENT " << premierRelatif << "\n";
    }
    return 0;
}
