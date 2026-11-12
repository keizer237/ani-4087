#include <iostream>
#include <vector>
#include <string>
#include <map>
#include <set>
using namespace std;

int main() {
    int A, T;
    cin >> A >> T;
    vector<string> noms(A), usages(A), mains(A), commandes(A);
    map<string, pair<string,string>> table = {
        {"SELECT",{"DROITE","SOURIS_G"}}, {"GRAB",{"DROITE","SOURIS_D"}},
        {"MENU",{"GAUCHE","TAB"}}, {"MOVE",{"GAUCHE","FLECHES"}},
        {"AIM_POSE",{"DROITE","AUCUNE"}}, {"GRIP_POSE",{"DROITE","AUCUNE"}},
        {"HAPTIC",{"DROITE","AUCUNE"}}, {"SELECT_LEFT",{"GAUCHE","SOURIS_M"}},
        {"GRAB_LEFT",{"GAUCHE","MAJ_G"}}, {"AIM_POSE_LEFT",{"GAUCHE","AUCUNE"}},
        {"GRIP_POSE_LEFT",{"GAUCHE","AUCUNE"}}, {"HAPTIC_LEFT",{"GAUCHE","AUCUNE"}},
        {"MOVE_RIGHT",{"DROITE","IJKL"}}
    };
    int droite = 0, gauche = 0, tete = 0;

    for (int i = 0; i < A; ++i) {
        cin >> noms[i] >> usages[i];
        mains[i] = table[usages[i]].first;
        commandes[i] = table[usages[i]].second;
        cout << noms[i] << " " << mains[i] << " " << commandes[i] << "\n";
        if (mains[i] == "DROITE") ++droite;
        else ++gauche;
    }

    for (int t = 1; t <= T; ++t) {
        int k;
        cin >> k;
        set<string> tenues;
        for (int j = 0; j < k; ++j) {
            string c; cin >> c; tenues.insert(c);
        }
        bool teteBouge = false;
        for (const string c : {"Z","Q","S","D","W","A"})
            if (tenues.count(c)) teteBouge = true;
        if (teteBouge) ++tete;

        cout << t;
        for (int i = 0; i < A; ++i) {
            cout << " ";
            string c = commandes[i], valeur = "-";
            if (c == "SOURIS_G" || c == "SOURIS_D" || c == "SOURIS_M" || c == "TAB" || c == "MAJ_G")
                valeur = tenues.count(c) ? "1" : "0";
            else if (c == "FLECHES") {
                int x = (tenues.count("F_DROITE") ? 1 : 0) - (tenues.count("F_GAUCHE") ? 1 : 0);
                int y = (tenues.count("F_HAUT") ? 1 : 0) - (tenues.count("F_BAS") ? 1 : 0);
                valeur = to_string(x) + "," + to_string(y);
            } else if (c == "IJKL") {
                int x = (tenues.count("L") ? 1 : 0) - (tenues.count("J") ? 1 : 0);
                int y = (tenues.count("I") ? 1 : 0) - (tenues.count("K") ? 1 : 0);
                valeur = to_string(x) + "," + to_string(y);
            }
            cout << valeur;
        }
        cout << "\n";
    }
    cout << "DROITE " << droite << "\nGAUCHE " << gauche << "\nTETE " << tete << "\n";
    return 0;
}
