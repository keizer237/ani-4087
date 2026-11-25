#include <iostream>
#include <string>
#include <vector>
using namespace std;

bool Majuscule(char c) {
    return c >= 'A' && c <= 'Z';
}

bool Chiffre(char c) {
    return c >= '0' && c <= '9';
}

bool Lettre(char c) {
    return Majuscule(c) || (c >= 'a' && c <= 'z');
}

bool EstCommentaire(const string &ligne) {
    size_t i = 0;
    while (i < ligne.size() && (ligne[i] == ' ' || ligne[i] == '\t')) {
        i++;
    }
    return ligne.compare(i, 2, "//") == 0;
}

int main() {
    string premiere;
    getline(cin, premiere);
    int n = premiere.empty() ? 0 : stoi(premiere);

    vector<string> lignes(n);
    for (int i = 0; i < n; i++) {
        getline(cin, lignes[i]);
        if (!lignes[i].empty() && lignes[i].back() == '\r') {
            lignes[i].pop_back();
        }
    }

    int entete = 0;
    while (entete < n && EstCommentaire(lignes[entete])) {
        entete++;
    }

    vector<string> variables;
    for (int l = 0; l < entete; l++) {
        const string &ligne = lignes[l];
        for (size_t i = 0; i + 3 <= ligne.size(); i++) {
            if (ligne.compare(i, 3, "NK_") != 0) {
                continue;
            }
            if (i > 0 && (Lettre(ligne[i - 1]) || Chiffre(ligne[i - 1]) || ligne[i - 1] == '_')) {
                continue;
            }
            size_t j = i + 3;
            while (j < ligne.size() && (Majuscule(ligne[j]) || Chiffre(ligne[j]) || ligne[j] == '_')) {
                j++;
            }
            if (j > i + 3 && j < ligne.size() && ligne[j] == '=') {
                string nom = ligne.substr(i, j - i);
                bool connu = false;
                for (const string &v : variables) {
                    if (v == nom) {
                        connu = true;
                    }
                }
                if (!connu) {
                    variables.push_back(nom);
                }
            }
        }
    }

    cout << "ENTETE " << entete << "\n";
    cout << "IGNOREES " << n - entete << "\n";
    if (variables.empty()) {
        cout << "VARIABLE AUCUNE\n";
    }
    for (const string &v : variables) {
        cout << "VARIABLE " << v << "\n";
    }
    cout << "PART " << (n > 0 ? 100 * entete / n : 0) << "\n";
    return 0;
}
