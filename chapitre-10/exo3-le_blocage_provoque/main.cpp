#include <iostream>
#include <string>
using namespace std;

int main() {
    int t;
    cin >> t;
    bool ouverte = false;
    for (int i = 1; i <= t; ++i) {
        string action;
        cin >> action;
        if (action == "WAIT") {
            if (ouverte) cout << i << " WAIT REFUSE\n";
            else cout << i << " WAIT OK\n";
        } else if (action == "BEGIN") {
            if (ouverte) cout << i << " BEGIN REFUSE\n";
            else {
                ouverte = true;
                cout << i << " BEGIN OK\n";
            }
        } else if (action == "END") {
            if (!ouverte) cout << i << " END REFUSE\n";
            else {
                ouverte = false;
                cout << i << " END OK\n";
            }
        }
    }
    cout << "OUVERTE " << (ouverte ? "OUI" : "NON") << "\n";
}
