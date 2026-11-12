#include <iostream>
#include <vector>
#include <string>
#include <map>
using namespace std;

int main() {
    int n;
    cin >> n;
    vector<string> noms, types;
    map<string, int> usages = {
        {"SELECT",0},{"GRAB",1},{"MENU",2},{"MOVE",3},
        {"AIM_POSE",4},{"GRIP_POSE",5},{"HAPTIC",6},
        {"SELECT_LEFT",7},{"GRAB_LEFT",8},{"AIM_POSE_LEFT",9},
        {"GRIP_POSE_LEFT",10},{"HAPTIC_LEFT",11},{"MOVE_RIGHT",12}
    };
    map<string, int> frequences;
    int attaches = 0;
    bool attache = false;

    for (int i = 0; i < n; ++i) {
        string ordre;
        cin >> ordre;
        if (ordre == "cree") {
            string nom, type, usage;
            cin >> nom >> type >> usage;
            noms.push_back(nom);
            types.push_back(type);
            if (frequences[nom] > 0) ++attaches; // compteur temporaire de doublons
            ++frequences[nom];
            cout << "ACTION " << noms.size() << " " << nom << " "
                 << type << " " << usages[usage] << "\n";
        } else if (ordre == "attache") {
            if (!attache) {
                attache = true;
                attaches = static_cast<int>(noms.size());
                cout << "ATTACHE " << attaches << "\n";
            } else {
                cout << "ATTACHE REFUSE\n";
            }
        } else if (ordre == "lit") {
            unsigned long long h;
            cin >> h;
            if (h == 0 || h > noms.size())
                cout << "LIT " << h << " INVALIDE\n";
            else if (!attache || h > static_cast<unsigned long long>(attaches))
                cout << "LIT " << h << " INCONNUE\n";
            else
                cout << "LIT " << h << " " << noms[h - 1] << "\n";
        }
    }

    int doublons = 0;
    for (const auto &p : frequences) doublons += p.second - 1;
    cout << "ACTIONS " << noms.size() << "\n";
    cout << "ATTACHEES " << (attache ? attaches : 0) << "\n";
    cout << "NOMS EN DOUBLE " << doublons << "\n";
    return 0;
}
