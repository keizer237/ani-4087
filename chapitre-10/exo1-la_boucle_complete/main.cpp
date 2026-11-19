#include <iostream>
#include <string>
#include <vector>
using namespace std;

int main() {
    int t, justes = 0, fautives = 0;
    cin >> t;
    for (int i = 1; i <= t; ++i) {
        int n;
        cin >> n;
        bool wait = false, begin = false, vues = false;
        bool gauche = false, droite = false, ended = false;
        string faute;
        int place = 0;
        for (int j = 1; j <= n; ++j) {
            string a;
            cin >> a;
            if (!faute.empty()) continue;
            if (ended) faute = "APRES_END";
            else if (a == "WAIT") {
                if (begin) faute = "WAIT_APRES_BEGIN";
                else wait = true;
            } else if (a == "BEGIN") {
                if (begin) faute = "DOUBLE_BEGIN";
                else if (!wait) faute = "BEGIN_SANS_WAIT";
                else begin = true;
            } else if (a == "VUES") {
                if (!wait) faute = "VUES_SANS_WAIT";
                else vues = true;
            } else if (a == "PREND_G" || a == "PREND_D") {
                bool &oeil = (a == "PREND_G") ? gauche : droite;
                if (!begin) faute = "PREND_SANS_BEGIN";
                else if (!vues) faute = "PREND_SANS_VUES";
                else if (oeil) faute = "DOUBLE_PREND";
                else oeil = true;
            } else if (a == "LACHE_G" || a == "LACHE_D") {
                bool &oeil = (a == "LACHE_G") ? gauche : droite;
                if (!oeil) faute = "LACHE_SANS_PREND";
                else oeil = false;
            } else if (a == "END") {
                if (!begin) faute = "END_SANS_BEGIN";
                else if (gauche || droite) faute = "END_IMAGE_PRISE";
                else ended = true;
            }
            if (!faute.empty()) place = j;
        }
        if (faute.empty() && !ended) {
            faute = "SANS_END";
            place = n + 1;
        }
        if (faute.empty()) {
            cout << i << " OK\n";
            ++justes;
        } else {
            cout << i << " FAUTE " << place << " " << faute << "\n";
            ++fautives;
        }
    }
    cout << "JUSTES " << justes << "\nFAUTIVES " << fautives << "\n";
}
