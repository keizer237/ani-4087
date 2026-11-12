#include <iostream>
#include <vector>
#include <string>
#include <map>
#include <set>
using namespace std;

struct Action { string nom, usage; };

vector<string> jouer(const vector<Action>& actions) {
    int U; cin >> U;
    map<string,string> table;
    for(int i=0;i<U;++i) {
        string usage, commande; cin>>usage>>commande;
        table[usage]=commande;
    }
    int T; cin>>T;
    vector<string> lignes;
    set<string> precedent;
    for(const auto &a:actions)
        if(!table.count(a.usage)) cout<<"INACTIVE "<<a.nom<<"\n";
    for(int t=1;t<=T;++t) {
        int k; cin>>k;
        set<string> presentes;
        for(int j=0;j<k;++j) { string c; cin>>c; presentes.insert(c); }
        string ligne=to_string(t);
        bool any=false;
        for(const auto &a:actions) {
            if(table.count(a.usage) && presentes.count(table[a.usage]) && !precedent.count(table[a.usage])) {
                ligne+=" "+a.nom; any=true;
            }
        }
        if(!any) ligne+=" -";
        cout<<ligne<<"\n";
        lignes.push_back(ligne);
        precedent=presentes;
    }
    return lignes;
}

int main() {
    int A; cin>>A;
    vector<Action> actions(A);
    for(auto &a:actions) cin>>a.nom>>a.usage;
    cout<<"TABLE 1\n";
    vector<string> un=jouer(actions);
    cout<<"TABLE 2\n";
    vector<string> deux=jouer(actions);
    cout<<"IDENTIQUES "<<((un==deux)?"OUI":"NON")<<"\n";
    return 0;
}
