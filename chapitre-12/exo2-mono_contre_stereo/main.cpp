#include <iostream>
#include <string>
#include <vector>
using namespace std;

int main() {
    int n = 0;
    cin >> n;

    long long mono = 0;
    long long uniques = 0;
    long long doubles = 0;
    vector<string> noms;

    for (int i = 0; i < n; i++) {
        string nom, point;
        long long cout_us = 0;
        cin >> nom >> cout_us >> point;
        mono += cout_us;
        if (point == "V") {
            doubles += cout_us;
            noms.push_back(nom);
        } else {
            uniques += cout_us;
        }
    }

    long long stereo = uniques + 2 * doubles;
    long long naif = 2 * mono;

    cout << "MONO " << mono << "\n";
    cout << "STEREO " << stereo << "\n";
    if (mono == 0) {
        cout << "RAPPORT AUCUN\n";
    } else {
        cout << "RAPPORT " << stereo * 100 / mono << "\n";
    }
    cout << "NAIF " << naif << "\n";
    cout << "ECONOMIE " << naif - stereo << "\n";

    cout << "DOUBLENT";
    if (noms.empty()) {
        cout << " AUCUN";
    }
    for (const string &nom : noms) {
        cout << " " << nom;
    }
    cout << "\n";
    return 0;
}
