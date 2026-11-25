#include <iostream>
#include <string>
#include <vector>
using namespace std;

long long LireNombre(const string &s, size_t &pos, bool &trouve) {
    while (pos < s.size() && s[pos] == ' ') {
        pos++;
    }
    bool negatif = false;
    if (pos < s.size() && (s[pos] == '+' || s[pos] == '-')) {
        negatif = s[pos] == '-';
        pos++;
    }
    long long valeur = 0;
    trouve = false;
    while (pos < s.size() && s[pos] >= '0' && s[pos] <= '9') {
        valeur = valeur * 10 + (s[pos] - '0');
        trouve = true;
        pos++;
    }
    return negatif ? -valeur : valeur;
}

string Interrupteur(const string &valeur) {
    if (valeur[0] == '0' || valeur == "false") {
        return "NON";
    }
    return "OUI";
}

int main() {
    string backend, demi, profondeur, liste;
    long long hz = 0, latence = 0;
    cin >> backend >> hz >> demi >> profondeur >> liste >> latence;
    string ligne;
    getline(cin, ligne);

    string loader;
    getline(cin, loader);

    bool libre = true;
    long long pose[5] = {0, 0, 0, 0, 0};
    getline(cin, ligne);
    if (ligne.compare(0, 5, "FIXE ") == 0) {
        libre = false;
        size_t pos = 5;
        for (int i = 0; i < 5; i++) {
            bool trouve = false;
            pose[i] = LireNombre(ligne, pos, trouve);
        }
    }

    getline(cin, ligne);
    int m = stoi(ligne);

    int appliquees = 0;
    int ignorees = 0;

    for (int i = 0; i < m; i++) {
        getline(cin, ligne);
        if (!ligne.empty() && ligne.back() == '\r') {
            ligne.pop_back();
        }
        size_t egal = ligne.find('=');
        string nom = ligne.substr(0, egal);
        string valeur = egal == string::npos ? "" : ligne.substr(egal + 1);

        bool applique = false;

        if (!valeur.empty()) {
            if (nom == "NK_XR_BACKEND") {
                if (valeur == "openxr") {
                    backend = "OPENXR";
                    applique = true;
                }
            } else if (nom == "NK_XR_HZ" || nom == "NK_XR_SIM_LATENCY_MS") {
                size_t pos = 0;
                bool trouve = false;
                long long nombre = LireNombre(valeur, pos, trouve);
                if (nom == "NK_XR_HZ") {
                    hz = nombre;
                } else {
                    latence = nombre;
                }
                applique = true;
            } else if (nom == "NK_XR_HALF_RATE") {
                demi = Interrupteur(valeur);
                applique = true;
            } else if (nom == "NK_XR_DEPTH_LAYER") {
                profondeur = Interrupteur(valeur);
                applique = true;
            } else if (nom == "NK_XR_LIST_EXT") {
                liste = Interrupteur(valeur);
                applique = true;
            } else if (nom == "NK_XR_OPENXR_LOADER") {
                loader = valeur;
                applique = true;
            } else if (nom == "NK_XR_SIM_POSE") {
                long long nombres[5] = {0, 0, 0, 0, 0};
                int compte = 0;
                size_t pos = 0;
                while (compte < 5 && pos < valeur.size()) {
                    bool trouve = false;
                    long long nombre = LireNombre(valeur, pos, trouve);
                    if (!trouve) {
                        break;
                    }
                    nombres[compte] = nombre;
                    compte++;
                    while (pos < valeur.size() && (valeur[pos] == ',' || valeur[pos] == ' ')) {
                        pos++;
                    }
                }
                if (compte == 5) {
                    libre = false;
                    for (int j = 0; j < 5; j++) {
                        pose[j] = nombres[j];
                    }
                    applique = true;
                }
            }
        }

        if (applique) {
            appliquees++;
        } else {
            ignorees++;
        }
    }

    cout << "BACKEND " << backend << "\n";
    cout << "HZ " << hz << "\n";
    cout << "DEMI " << demi << "\n";
    cout << "PROFONDEUR " << profondeur << "\n";
    cout << "LISTE " << liste << "\n";
    cout << "LOADER " << loader << "\n";
    cout << "LATENCE " << latence << "\n";
    if (libre) {
        cout << "POSE LIBRE\n";
    } else {
        cout << "POSE FIXE " << pose[0] << " " << pose[1] << " " << pose[2] << " " << pose[3] << " " << pose[4] << "\n";
    }
    cout << "APPLIQUEES " << appliquees << "\n";
    cout << "IGNOREES " << ignorees << "\n";
    return 0;
}
