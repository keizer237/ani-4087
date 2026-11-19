#include <iostream>
#include <string>
using namespace std;

int main() {
    int n, muettes = 0;
    cin >> n;
    for (int i = 1; i <= n; ++i) {
        string fin, instant, pose, espace;
        int g, d;
        cin >> fin >> g >> d >> instant >> pose >> espace;
        string symptomes;
        auto ajouter = [&](const string &s) {
            if (!symptomes.empty()) symptomes += " ";
            symptomes += s;
        };
        if (fin == "JAMAIS") ajouter("FIGE");
        if (fin == "SI_RENDU") ajouter("NE_REPART_PAS");
        if (!g) ajouter("OEIL_NOIR_G");
        if (!d) ajouter("OEIL_NOIR_D");
        if (instant == "N") ajouter("TREMBLE");
        if (pose == "F") ajouter("DE_TRAVERS");
        if (espace == "L") ajouter("DECALE");
        cout << i << " CASQUE " << (symptomes.empty() ? "AUCUN" : symptomes) << "\n";
        bool dit = fin != "TOUJOURS" || !g || !d;
        cout << i << " SIMULATEUR " << (dit ? "DIT" : "MUET") << "\n";
        if (!dit && !symptomes.empty()) ++muettes;
    }
    cout << "MUETTES " << muettes << "\n";
}
