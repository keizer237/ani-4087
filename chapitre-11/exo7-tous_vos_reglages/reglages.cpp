#include <iostream>
#include <string>
#include <vector>
using namespace std;

struct Reglage {
    string nom;
    bool lit = false;
    bool ecrit = false;
    bool env = false;
    bool getenv = false;
};

int main() {
    int r = 0;
    cin >> r;

    vector<Reglage> reglages;
    for (int i = 0; i < r; i++) {
        string nom, action;
        cin >> nom >> action;

        int index = -1;
        for (size_t j = 0; j < reglages.size(); j++) {
            if (reglages[j].nom == nom) {
                index = (int)j;
            }
        }
        if (index == -1) {
            Reglage nouveau;
            nouveau.nom = nom;
            reglages.push_back(nouveau);
            index = (int)reglages.size() - 1;
        }

        if (action == "LIT") reglages[index].lit = true;
        if (action == "ECRIT") reglages[index].ecrit = true;
        if (action == "ENV") reglages[index].env = true;
        if (action == "GETENV") reglages[index].getenv = true;
    }

    int menus = 0;
    for (const Reglage &g : reglages) {
        string classe;
        if (g.getenv) {
            classe = "CACHE";
        } else if (!g.lit) {
            classe = "FANTOME";
        } else if (!g.ecrit && !g.env) {
            classe = "CONSTANTE";
        } else {
            classe = "MENU";
            menus++;
        }
        cout << g.nom << " " << classe << "\n";
    }

    cout << "MENU " << menus << " SUR " << reglages.size() << "\n";
    return 0;
}
