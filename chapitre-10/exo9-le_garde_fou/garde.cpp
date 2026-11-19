#include <iostream>
#include <string>
using namespace std;

class Session {
public:
    bool ouverte = false;
    int debuts = 0, fins = 0, refus = 0;

    bool Wait() {
        if (ouverte) { ++refus; return false; }
        return true;
    }

    bool Begin() {
        if (ouverte) { ++refus; return false; }
        ouverte = true;
        ++debuts;
        return true;
    }

    bool End() {
        if (!ouverte) { ++refus; return false; }
        ouverte = false;
        ++fins;
        return true;
    }
};

class GardeTrame {
    Session &s;
public:
    explicit GardeTrame(Session &session) : s(session) {}
    GardeTrame(const GardeTrame &) = delete;
    GardeTrame &operator=(const GardeTrame &) = delete;
    ~GardeTrame() { s.End(); }
};

void executer(const string &sequence, bool garde) {
    Session s;
    int images = 0;
    bool stop = false;
    for (char c : sequence) {
        if (stop) break;
        if (!s.Wait()) continue;
        if (!s.Begin()) continue;
        if (garde) {
            GardeTrame g(s);
            if (c == 'N') ++images;
            if (c == 'C') continue;
            if (c == 'R') { stop = true; }
        } else {
            if (c == 'N') ++images;
            if (c == 'C' || c == 'R') {
                if (c == 'R') stop = true;
                if (c == 'C') continue;
            }
            s.End();
        }
    }
    cout << (garde ? "AVEC" : "SANS") << " DEBUTS " << s.debuts
         << " FINS " << s.fins << " REFUS " << s.refus
         << " IMAGES " << images << " OUVERTE " << (s.ouverte ? "OUI" : "NON") << "\n";
}

int main() {
    int t;
    string s;
    cin >> t >> s;
    executer(s, false);
    executer(s, true);
}
