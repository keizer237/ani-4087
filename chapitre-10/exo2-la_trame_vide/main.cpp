#include <iostream>
#include <string>
using namespace std;

int main() {
    int n, t;
    cin >> n >> t;
    if (n < 1 || n > 4) {
        cout << "CHAINE REFUSEE\n";
        return 0;
    }
    string s;
    if (t > 0) cin >> s;
    int prochaine = 0, rendues = 0, sautees = 0;
    for (int i = 0; i < t; ++i) {
        if (s[i] == '1') {
            cout << i + 1 << " OUI 1 " << i << " " << prochaine << "\n";
            prochaine = (prochaine + 1) % n;
            ++rendues;
        } else {
            cout << i + 1 << " NON 0\n";
            ++sautees;
        }
    }
    cout << "FINS " << t << "\nRENDUES " << rendues
         << "\nSAUTEES " << sautees << "\nPROCHAINE " << prochaine << "\n";
}
