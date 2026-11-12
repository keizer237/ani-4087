#include <iostream>
using namespace std;

int main() {
    int T;
    cin >> T;
    int current = 0, changed = 0, active = 0;
    int precedentP = 0, appuisReels = 0, saisies = 0, syncRefusees = 0;

    for (int i = 1; i <= T; ++i) {
        int p, s, f;
        cin >> p >> s >> f;
        if (p == 1 && precedentP == 0) ++appuisReels;
        precedentP = p;

        for (int j = 0; j < s; ++j) {
            if (f == 0) {
                ++syncRefusees;
            } else {
                changed = (p != current) ? 1 : 0;
                current = p;
                active = 1;
            }
        }

        bool saisit = current && changed;
        if (saisit) ++saisies;
        cout << i << " " << current << " " << changed << " " << active
             << " " << (saisit ? "SAISIT" : "-") << "\n";
    }
    cout << "APPUIS REELS " << appuisReels << "\n";
    cout << "SAISIES " << saisies << "\n";
    cout << "SYNC REFUSEES " << syncRefusees << "\n";
    return 0;
}
