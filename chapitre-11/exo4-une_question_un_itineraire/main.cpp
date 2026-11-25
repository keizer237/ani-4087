#include <iostream>
#include <string>
using namespace std;

void Nettoyer(string &s) {
    if (!s.empty() && s.back() == '\r') {
        s.pop_back();
    }
}

int main() {
    string ligne;
    getline(cin, ligne);
    int k = stoi(ligne);

    for (int i = 1; i <= k; i++) {
        string chemin;
        getline(cin, chemin);
        Nettoyer(chemin);

        getline(cin, ligne);
        int l = stoi(ligne);

        string texte = "";
        for (int j = 0; j < l; j++) {
            string contenu;
            getline(cin, contenu);
            Nettoyer(contenu);
            texte += contenu + "\n";
        }

        if (chemin == "-") {
            cout << i << " REGISTRE AUCUN\n";
            continue;
        }

        cout << i << " MANIFESTE " << chemin << "\n";

        if (l == -1) {
            cout << i << " ECHEC ILLISIBLE\n";
            continue;
        }

        size_t cle = texte.find("\"library_path\"");
        if (cle == string::npos) {
            cout << i << " ECHEC CLE\n";
            continue;
        }

        size_t deuxPoints = texte.find(':', cle + 14);
        if (deuxPoints == string::npos) {
            cout << i << " ECHEC DEUX_POINTS\n";
            continue;
        }

        size_t debut = texte.find('"', deuxPoints);
        size_t fin = debut == string::npos ? string::npos : texte.find('"', debut + 1);
        if (debut == string::npos || fin == string::npos) {
            cout << i << " ECHEC GUILLEMET\n";
            continue;
        }

        string brut = texte.substr(debut + 1, fin - debut - 1);
        string valeur = "";
        for (size_t p = 0; p < brut.size(); p++) {
            if (brut[p] == '\\' && p + 1 < brut.size() && brut[p + 1] == '\\') {
                continue;
            }
            valeur += brut[p];
        }

        if (valeur.empty()) {
            cout << i << " ECHEC VIDE\n";
            continue;
        }

        cout << i << " VALEUR " << valeur << "\n";

        bool absolu = (valeur.size() >= 2 && valeur[1] == ':') || valeur[0] == '\\' || valeur[0] == '/';
        string charge = valeur;
        if (absolu) {
            cout << i << " ABSOLU\n";
        } else {
            cout << i << " RELATIF\n";
            size_t dernier = chemin.find_last_of("\\/");
            charge = chemin.substr(0, dernier + 1) + valeur;
        }
        cout << i << " CHARGE " << charge << "\n";
    }
    return 0;
}
