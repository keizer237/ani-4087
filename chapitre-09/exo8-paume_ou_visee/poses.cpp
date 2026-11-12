#include <iostream>
#include <vector>
#include <cmath>
using namespace std;

struct V { long long x,y,z; };

V rotation(V p, int k) {
    if (k == 0) return p;
    if (k == 1) return {p.z,p.y,-p.x};
    if (k == 2) return {-p.x,p.y,-p.z};
    return {-p.z,p.y,p.x};
}
V position(V tete, V locale, int k) {
    V r = rotation(locale,k);
    return {tete.x+r.x,tete.y+r.y,tete.z+r.z};
}
int proche(V p, const vector<V>& objets) {
    int meilleur = -1;
    long long dmin = 22501;
    for (int i=0;i<(int)objets.size();++i) {
        long long dx=objets[i].x-p.x, dy=objets[i].y-p.y, dz=objets[i].z-p.z;
        long long d=dx*dx+dy*dy+dz*dz;
        if (d<=22500 && (meilleur==-1 || d<dmin)) meilleur=i, dmin=d;
    }
    return meilleur;
}
int main() {
    int H,M; cin>>H>>M;
    vector<V> tetes(H), objets(M);
    vector<int> angles(H);
    for(int i=0;i<H;++i) cin>>tetes[i].x>>tetes[i].y>>tetes[i].z>>angles[i];
    for(auto &o:objets) cin>>o.x>>o.y>>o.z;

    for(int i=0;i<H;++i) {
        V pd=position(tetes[i],{180,-300,-250},angles[i]);
        V vd=position(tetes[i],{180,-250,-400},angles[i]);
        V pg=position(tetes[i],{-180,-300,-250},angles[i]);
        V vg=position(tetes[i],{-180,-250,-400},angles[i]);
        cout<<"TETE "<<i+1<<"\n";
        cout<<"PAUME D "<<pd.x<<" "<<pd.y<<" "<<pd.z<<"\n";
        cout<<"VISEE D "<<vd.x<<" "<<vd.y<<" "<<vd.z<<"\n";
        cout<<"PAUME G "<<pg.x<<" "<<pg.y<<" "<<pg.z<<"\n";
        cout<<"VISEE G "<<vg.x<<" "<<vg.y<<" "<<vg.z<<"\n";
        int a=proche(pd,objets), b=proche(vd,objets);
        cout<<"SAISIE PAUME "<<(a<0?"AUCUNE":to_string(a+1))<<"\n";
        cout<<"SAISIE VISEE "<<(b<0?"AUCUNE":to_string(b+1))<<"\n";
        if(i==H-1) {
            long long dx=pd.x-vd.x,dy=pd.y-vd.y,dz=pd.z-vd.z;
            cout<<"ECART "<<llround(sqrt((double)(dx*dx+dy*dy+dz*dz)))<<"\n";
        }
    }
    return 0;
}
