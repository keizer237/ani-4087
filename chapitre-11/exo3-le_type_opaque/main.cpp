#include <iostream>
#include <map>
#include <queue>
#include <set>
#include <string>
#include <vector>
using namespace std;

bool FinitParCpp(const string &nom) {
    return nom.size() >= 4 && nom.compare(nom.size() - 4, 4, ".cpp") == 0;
}

int main() {
    int e = 0;
    cin >> e;
    set<string> externes;
    for (int i = 0; i < e; i++) {
        string nom;
        cin >> nom;
        externes.insert(nom);
    }

    int f = 0;
    cin >> f;
    vector<string> fichiers;
    map<string, vector<string>> inclusions;
    for (int i = 0; i < f; i++) {
        string nom;
        int k = 0;
        cin >> nom >> k;
        vector<string> liste(k);
        for (int j = 0; j < k; j++) {
            cin >> liste[j];
        }
        fichiers.push_back(nom);
        inclusions[nom] = liste;
    }

    int unites = 0;
    int touchees = 0;

    for (const string &unite : fichiers) {
        if (!FinitParCpp(unite)) {
            continue;
        }
        unites++;

        map<string, string> parent;
        set<string> vus;
        queue<string> file;
        vus.insert(unite);
        file.push(unite);
        string trouve = "";

        while (!file.empty() && trouve == "") {
            string courant = file.front();
            file.pop();
            if (inclusions.count(courant) == 0) {
                continue;
            }
            for (const string &inclus : inclusions[courant]) {
                if (vus.count(inclus) > 0) {
                    continue;
                }
                vus.insert(inclus);
                parent[inclus] = courant;
                if (externes.count(inclus) > 0) {
                    trouve = inclus;
                    break;
                }
                file.push(inclus);
            }
        }

        if (trouve == "") {
            cout << unite << " NON\n";
        } else {
            touchees++;
            string chemin = trouve;
            string noeud = trouve;
            while (noeud != unite) {
                noeud = parent[noeud];
                chemin = noeud + ">" + chemin;
            }
            cout << unite << " OUI " << chemin << "\n";
        }
    }

    cout << "TOUCHEES " << touchees << " SUR " << unites << "\n";
    return 0;
}
