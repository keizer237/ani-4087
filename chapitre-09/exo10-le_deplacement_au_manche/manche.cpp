#include <iostream>
using namespace std;

int main() {
    long long v;
    int T;
    cin >> v >> T;
    long long X=0, Z=0;
    int diagonales=0;

    for(int t=1;t<=T;++t) {
        int k,n;
        cin>>k>>n;
        bool droite=false, gauche=false, haut=false, bas=false;
        for(int i=0;i<n;++i) {
            string f; cin>>f;
            if(f=="F_DROITE") droite=true;
            if(f=="F_GAUCHE") gauche=true;
            if(f=="F_HAUT") haut=true;
            if(f=="F_BAS") bas=true;
        }
        int x = (droite ? 1 : 0) - (gauche ? 1 : 0);
        int y = (haut ? 1 : 0) - (bas ? 1 : 0);
        if(x!=0 && y!=0) ++diagonales;

        int ax=0,az=-1,dx=1,dz=0;
        if(k==1) { ax=-1; az=0; dx=0; dz=-1; }
        if(k==2) { ax=0; az=1; dx=-1; dz=0; }
        if(k==3) { ax=1; az=0; dx=0; dz=1; }

        X += v * (y*ax + x*dx);
        Z += v * (y*az + x*dz);
        cout<<t<<" "<<x<<","<<y<<" "<<X<<" "<<Z<<"\n";
    }
    cout<<"DECALAGE "<<X<<" "<<Z<<"\n";
    cout<<"DIAGONALES "<<diagonales<<"\n";
    return 0;
}
