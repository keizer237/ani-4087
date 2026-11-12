#include <iostream>
#include <string>
using namespace std;

int main() {
    int T;
    cin >> T;
    string s;
    if (T > 0) cin >> s;
    int precedent = 0, appuis = 0, relaches = 0, fauxRelaches = 0, tenues = 0;

    for (int i = 0; i < T; ++i) {
        int active = (s[i] == 'x') ? 0 : 1;
        int current = (s[i] == '1') ? 1 : 0;
        int changed = (current != precedent) ? 1 : 0;
        if (current && changed) ++appuis;
        if (!current && changed) {
            ++relaches;
            if (!active) ++fauxRelaches;
        }
        if (current) ++tenues;
        cout << i + 1 << " " << current << " " << changed << " " << active << "\n";
        precedent = current;
    }
    cout << "APPUIS " << appuis << "\n";
    cout << "RELACHES " << relaches << "\n";
    cout << "FAUX RELACHES " << fauxRelaches << "\n";
    cout << "TENUES " << tenues << "\n";
    return 0;
}
