#include <iostream>
#include <set>
#include <string>
#include <vector>
using namespace std;

vector<string> LireListe() {
    int n = 0;
    cin >> n;
    vector<string> noms(n);
    for (int i = 0; i < n; i++) {
        cin >> noms[i];
    }
    return noms;
}

int main() {
    vector<string> a = LireListe();
    vector<string> b = LireListe();

    set<string> ensembleA(a.begin(), a.end());
    set<string> ensembleB(b.begin(), b.end());

    int communs = 0;
    for (const string &nom : ensembleA) {
        if (ensembleB.count(nom) > 0) {
            communs++;
        }
    }

    cout << "DEUX " << communs << "\n";

    set<string> vus;
    for (const string &nom : a) {
        if (ensembleB.count(nom) == 0 && vus.insert(nom).second) {
            cout << "SEUL_A " << nom << "\n";
        }
    }
    for (const string &nom : b) {
        if (ensembleA.count(nom) == 0 && vus.insert(nom).second) {
            cout << "SEUL_B " << nom << "\n";
        }
    }

    int reunis = (int)ensembleA.size() + (int)ensembleB.size() - communs;
    cout << "DIFFERENTES " << reunis - communs << " SUR " << reunis << "\n";
    return 0;
}
