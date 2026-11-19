#include <iostream>
#include <string>
using namespace std;

int main() {
    int k, n;
    cin >> k >> n;
    int indexG = 0, indexD = 0;
    bool priseG = false, priseD = false, ouverte = false;
    int journal = 0, avertissements = 0, silencieux = 0;
    for (int i = 1; i <= n; ++i) {
        string op, oeil;
        cin >> op;
        if (op == "wait") {
            if (ouverte) {
                cout << i << " wait REFUSE\n";
                ++journal;
            } else cout << i << " wait OK\n";
        } else if (op == "begin") {
            if (ouverte) {
                cout << i << " begin REFUSE\n";
                ++journal;
            } else {
                ouverte = true;
                cout << i << " begin OK\n";
            }
        } else if (op == "acquire") {
            cin >> oeil;
            bool &prise = oeil == "G" ? priseG : priseD;
            int index = oeil == "G" ? indexG : indexD;
            if (prise) ++silencieux;
            else {
                prise = true;
                cout << i << " acquire " << oeil << " OK " << index << "\n";
            }
        } else if (op == "release") {
            cin >> oeil;
            bool &prise = oeil == "G" ? priseG : priseD;
            int &index = oeil == "G" ? indexG : indexD;
            if (!prise) ++silencieux;
            else {
                prise = false;
                index = (index + 1) % k;
                cout << i << " release " << oeil << " OK\n";
            }
        } else if (op == "end") {
            string g;
            cin >> g;
            if (g == "-") {
                if (!ouverte) {
                    cout << i << " end REFUSE AUCUNE\n";
                    ++journal;
                } else {
                    ouverte = false;
                    cout << i << " end OK\n";
                }
            } else {
                int d;
                cin >> d;
                if (!ouverte) {
                    cout << i << " end REFUSE AUCUNE\n";
                    ++journal;
                } else {
                    string refuse;
                    if (stoi(g) && priseG) refuse = "G";
                    else if (d && priseD) refuse = "D";
                    ouverte = false;
                    if (!refuse.empty()) {
                        cout << i << " end REFUSE ACQUISE " << refuse << "\n";
                        ++journal;
                    } else {
                        string avert;
                        if (stoi(g) && !priseG) { avert += "G"; ++avertissements; }
                        if (d && !priseD) { if (!avert.empty()) avert += " "; avert += "D"; ++avertissements; }
                        cout << i << " end OK";
                        if (!avert.empty()) cout << " AVERT " << avert;
                        cout << "\n";
                    }
                }
            }
        }
    }
    cout << "JOURNAL " << journal << "\nAVERTISSEMENTS " << avertissements
         << "\nSILENCIEUX " << silencieux << "\n";
}
