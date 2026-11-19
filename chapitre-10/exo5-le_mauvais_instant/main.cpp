#include <iostream>
#include <string>
#include <cstdlib>
#include <algorithm>
using namespace std;

int main() {
    long long w;
    int t;
    cin >> w >> t;
    long long fausses = 0, pireCasque = 0, pireSimulateur = 0;
    for (int i = 1; i <= t; ++i) {
        long long p, s, a;
        char m;
        cin >> p >> s >> a >> m;
        long long soumis = w * (m == 'R' ? p : s);
        long long casque = soumis - w * p;
        long long simulateur = w * a - w * p;
        cout << i << " CASQUE " << casque << " SIMULATEUR " << simulateur << "\n";
        if (casque != 0) ++fausses;
        pireCasque = max(pireCasque, llabs(casque));
        pireSimulateur = max(pireSimulateur, llabs(simulateur));
    }
    cout << "FAUSSES " << fausses << "\nPIRE CASQUE " << pireCasque
         << "\nPIRE SIMULATEUR " << pireSimulateur << "\n";
}
