#include <iostream>
#include <string>
using namespace std;

int main() {
    int k = 0;
    cin >> k;

    if (k == 0) {
        cout << "AUCUNE MACHINE\n";
        return 0;
    }

    for (int i = 1; i <= k; i++) {
        string d, v, l, r, b, g;
        cin >> d >> v >> l >> r >> b >> g;

        int chargees = 0;
        int liberees = 0;
        bool casque = false;

        if (d == "SIMULATEUR") {
            cout << i << " BACKEND SIMULATEUR DEMANDE\n";
        } else {
            bool chargee = false;
            bool entree = false;
            string source = "";

            if (v != "-") {
                if (v == "ABSENT") {
                    cout << i << " VARIABLE IGNOREE\n";
                } else {
                    cout << i << " VARIABLE CHARGEE\n";
                    chargees++;
                    chargee = true;
                    entree = v == "BON";
                    source = "VARIABLE";
                }
            }

            if (!chargee) {
                if (l == "ABSENT") {
                    cout << i << " LOADER ABSENT\n";
                } else {
                    cout << i << " LOADER CHARGE\n";
                    chargees++;
                    chargee = true;
                    entree = l == "BON";
                    source = "LOADER";
                }
            }

            if (chargee && !entree) {
                cout << i << " SANS_ENTREE\n";
                liberees++;
                chargee = false;
            }

            if (!entree) {
                cout << i << " DIRECT " << r << "\n";
                if (r == "NEGO_KO" || r == "BON") {
                    chargees++;
                    chargee = true;
                }
                if (r == "BON") {
                    entree = true;
                    source = "DIRECT";
                }
            }

            if (!entree) {
                cout << i << " BACKEND INDISPONIBLE\n";
                if (chargee) {
                    liberees++;
                }
            } else {
                cout << i << " BACKEND OPENXR " << source << "\n";
                if (b == "NON") {
                    cout << i << " LIAISON ECHOUEE\n";
                    liberees++;
                } else {
                    casque = true;
                }
            }
        }

        if (casque) {
            cout << i << " NIVEAU 1 CASQUE\n";
        } else if (g == "OUI") {
            cout << i << " NIVEAU 2 SIMULATEUR CARTE\n";
        } else {
            cout << i << " NIVEAU 3 SIMULATEUR LOGICIEL\n";
        }
        cout << i << " CHARGEES " << chargees << " LIBEREES " << liberees << "\n";
    }
    return 0;
}
