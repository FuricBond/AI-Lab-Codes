#include<bits/stdc++.h>
using namespace std;

const int C=30, V=10;
double cx[C+1], cy[C+1];
int dem[C+1];
const int CAP=50;
const double BATT=60;

const int P=30, IT=200;
const double w=0.7, c1=1.5, c2=1.5;
double x[P][C], v[P][C], pb[P][C], pbf[P];
double gb[C], gbf=1e18;

double rnd(){ return (double)rand()/RAND_MAX; }

double dist(int a,int b){
    return sqrt((cx[a]-cx[b])*(cx[a]-cx[b])+(cy[a]-cy[b])*(cy[a]-cy[b]));
}

double rate(int load){ return 0.15+0.004*load; }   // kWh per km

double routeEnergy(vector<int> &r){
    int load=0;
    for(int c:r) load+=dem[c];
    double e=0;
    int cur=0;
    for(int c:r){ e+=dist(cur,c)*rate(load); load-=dem[c]; cur=c; }
    return e+dist(cur,0)*rate(0);
}

// particle position = 30 real numbers. sorting them gives the visiting order
// (random key encoding), then the order is cut into vehicle routes
vector<vector<int>> decode(double key[]){
    vector<int> ord;
    for(int i=0;i<C;i++) ord.push_back(i+1);
    sort(ord.begin(),ord.end(),[&](int a,int b){ return key[a-1]<key[b-1]; });

    vector<vector<int>> routes;
    vector<int> r;
    int load=0;
    for(int c:ord){
        vector<int> t=r;
        t.push_back(c);
        if(load+dem[c]<=CAP && routeEnergy(t)<=BATT){ r=t; load+=dem[c]; }
        else{
            if(!r.empty()) routes.push_back(r);
            r.clear(); r.push_back(c); load=dem[c];
        }
    }
    if(!r.empty()) routes.push_back(r);
    return routes;
}

double fitness(double key[]){
    vector<vector<int>> rs=decode(key);
    double e=0;
    for(auto &r:rs) e+=routeEnergy(r);
    if(rs.size()>V) e+=1000*(rs.size()-V);
    return e;
}

int main(){
    srand(7);   // same customers every run
    cx[0]=50; cy[0]=50;
    for(int i=1;i<=C;i++){ cx[i]=rand()%101; cy[i]=rand()%101; dem[i]=4+rand()%12; }
    srand(time(0));

    for(int i=0;i<P;i++){
        for(int d=0;d<C;d++){
            x[i][d]=rnd();
            v[i][d]=(rnd()-0.5)*0.2;
            pb[i][d]=x[i][d];
        }
        pbf[i]=fitness(x[i]);
        if(pbf[i]<gbf){ gbf=pbf[i]; for(int d=0;d<C;d++) gb[d]=x[i][d]; }
    }
    double before=gbf;

    for(int it=0;it<IT;it++){
        for(int i=0;i<P;i++){
            for(int d=0;d<C;d++){
                v[i][d]=w*v[i][d]+c1*rnd()*(pb[i][d]-x[i][d])+c2*rnd()*(gb[d]-x[i][d]);
                v[i][d]=max(-0.2,min(0.2,v[i][d]));
                x[i][d]+=v[i][d];
                x[i][d]=max(0.0,min(1.0,x[i][d]));
            }
            double f=fitness(x[i]);
            if(f<pbf[i]){ pbf[i]=f; for(int d=0;d<C;d++) pb[i][d]=x[i][d]; }
            if(f<gbf){ gbf=f; for(int d=0;d<C;d++) gb[d]=x[i][d]; }
        }
        if(it%40==0) cout<<"Iteration "<<it<<" : total energy = "<<gbf<<" kWh\n";
    }

    cout<<fixed<<setprecision(2);
    vector<vector<int>> rs=decode(gb);
    cout<<"\nBest delivery plan:\n";
    for(int k=0;k<rs.size();k++){
        int load=0;
        for(int c:rs[k]) load+=dem[c];
        double e=routeEnergy(rs[k]);
        cout<<"EV"<<k+1<<": Depot";
        for(int c:rs[k]) cout<<"->C"<<c;
        cout<<"->Depot  load "<<load<<" kg, energy "<<e<<" kWh (battery "<<BATT<<")\n";
    }
    cout<<"\nVehicles used = "<<rs.size()<<" / "<<V<<"\n";
    cout<<"Energy before optimization = "<<before<<" kWh\n";
    cout<<"Energy after PSO           = "<<gbf<<" kWh\n";
    return 0;
}
