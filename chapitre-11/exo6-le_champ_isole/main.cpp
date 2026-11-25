#include <iostream>
#include <sstream>
#include <string>
#include <vector>
using namespace std;

bool EstSigne(char c) {
    return (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z') || (c >= '0' && c <= '9') || c == '_';
}

bool ContientMot(const string &texte, const string &nom) {
    size_t pos = texte.find(nom);
    while (pos != string::npos) {
        bool avant = pos == 0 || !EstSigne(texte[pos - 1]);
        size_t fin = pos + nom.size();
        bool apres = fin >= texte.size() || !EstSigne(texte[fin]);
        if (avant && apres) {
            return true;
        }
        pos = texte.find(nom, pos + 1);
    }
    return false;
}

bool ContientUn(const string &texte, const vector<string> &noms) {
    for (const string &nom : noms) {
        if (ContientMot(texte, nom)) {
            return true;
        }
    }
    return false;
}

bool EstCommentaire(const string &texte) {
    size_t i = 0;
    while (i < texte.size() && texte[i] == ' ') {
        i++;
    }
    return texte.compare(i, 2, "//") == 0;
}

vector<string> LireNoms(const string &ligne) {
    istringstream flux(ligne);
    string etiquette;
    int k = 0;
    flux >> etiquette >> k;
    vector<string> noms(k);
    for (int i = 0; i < k; i++) {
        flux >> noms[i];
    }
    return noms;
}

int main() {
    string ligne;
    getline(cin, ligne);
    vector<string> backend = LireNoms(ligne);
    getline(cin, ligne);
    vector<string> definis = LireNoms(ligne);
    getline(cin, ligne);
    int n = stoi(ligne);

    int decisions = 0;
    int fuites = 0;
    int nbDefinis = 0;

    for (int numero = 1; numero <= n; numero++) {
        getline(cin, ligne);
        if (!ligne.empty() && ligne.back() == '\r') {
            ligne.pop_back();
        }

        size_t espace = ligne.find(' ');
        string zone = ligne.substr(0, espace);
        string texte = espace == string::npos ? "" : ligne.substr(espace + 1);

        if (EstCommentaire(texte)) {
            continue;
        }

        bool aBackend = ContientUn(texte, backend);
        bool aDefini = ContientUn(texte, definis);

        if (aBackend && zone == "INIT") {
            decisions++;
        }
        if (aBackend && (zone == "BOUCLE" || zone == "SCENE")) {
            fuites++;
            cout << "FUITE " << numero << " " << zone << "\n";
        }
        if (aDefini && zone != "FABRIQUE") {
            nbDefinis++;
            cout << "DEFINI " << numero << " " << zone << "\n";
        }
    }

    cout << "DECISIONS " << decisions << "\n";
    cout << "FUITES " << fuites << "\n";
    cout << "DEFINIS " << nbDefinis << "\n";
    cout << (fuites == 0 && nbDefinis == 0 ? "ABSTRACTION TENUE" : "ABSTRACTION FUIT") << "\n";
    return 0;
}
