#include <iostream>
#include <string>
using namespace std;

int main() {
    long long v = 0, dt = 0, t = 0;
    cin >> v >> dt >> t;

    cout << "ATTENDUE " << t * v * dt << "\n";

    int n = 0;
    cin >> n;

    int fausses = 0;
    for (int i = 1; i <= n; i++) {
        long long e = 0, k = 0;
        string place;
        cin >> e >> place >> k;

        long long u = place == "DEHORS" ? 1 : e;
        long long position = t * u * v * dt / k;

        string verdict = "JUSTE";
        if (u > k) {
            verdict = "TROP_VITE";
        } else if (u < k) {
            verdict = "TROP_LENT";
        }
        if (verdict != "JUSTE") {
            fausses++;
        }

        cout << i << " MAJ " << u << " POSITION " << position << " " << verdict << "\n";
    }

    cout << "FAUSSES " << fausses << "\n";
    return 0;
}
