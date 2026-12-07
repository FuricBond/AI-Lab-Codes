#include<bits/stdc++.h>
using namespace std;

const int C=30, V=10;
double cx[C+1], cy[C+1];   // index 0 is the depot
int dem[C+1];              // package weight in kg
const int CAP=50;          // load limit of each vehicle (kg)
const double BATT=60;      // battery capacity (kWh)
const int POP=60, GEN=400;

double rnd(){ return (double)rand()/RAND_MAX; }

double dist(int a,int b){
    return sqrt((cx[a]-cx[b])*(cx[a]-cx[b])+(cy[a]-cy[b])*(cy[a]-cy[b]));
}

// energy per km grows with the load being carried
double rate(int load){ return 0.15+0.004*load; }

double routeEnergy(vector<int> &r){
    int load=0;
    for(int c:r) load+=dem[c];
    double e=0;
    int cur=0;
    for(int c:r){
        e+=dist(cur,c)*rate(load);
        load-=dem[c];
        cur=c;
    }
    e+=dist(cur,0)*rate(0);
    return e;
}

// chromosome = order of 30 customers. split it into vehicle routes
// whenever the next customer would break the capacity or battery limit
vector<vector<int>> split(vector<int> &ch){
    vector<vector<int>> routes;
    vector<int> r;
    int load=0;
    for(int c:ch){
        vector<int> t=r;
        t.push_back(c);
        if(load+dem[c]<=CAP && routeEnergy(t)<=BATT){
            r=t;
            load+=dem[c];
        }
        else{
            if(!r.empty()) routes.push_back(r);
            r.clear();
            r.push_back(c);
            load=dem[c];
        }
    }
    if(!r.empty()) routes.push_back(r);
    return routes;
}

double cost(vector<int> &ch){
    vector<vector<int>> rs=split(ch);
    double e=0;
    for(auto &r:rs) e+=routeEnergy(r);
    if(rs.size()>V) e+=1000*(rs.size()-V);   // more vehicles than we have
    return e;
}

vector<int> pick(vector<vector<int>> &pop){
    vector<int> &a=pop[rand()%POP];
    vector<int> &b=pop[rand()%POP];
    return cost(a)<cost(b) ? a : b;
}

vector<int> orderCross(vector<int> &a,vector<int> &b){
    int l=rand()%C, r=rand()%C;
    if(l>r) swap(l,r);
    vector<int> ch(C,-1);
    vector<bool> used(C+1,false);
    for(int i=l;i<=r;i++){ ch[i]=a[i]; used[a[i]]=true; }
    int pos=0;
    for(int x:b){
        if(used[x]) continue;
        while(ch[pos]!=-1) pos++;
        ch[pos]=x;
    }
    return ch;
}

void mutate(vector<int> &ch){
    if(rnd()<0.3){
        // reverse a small part of the order
        int i=rand()%C, j=rand()%C;
        if(i>j) swap(i,j);
        reverse(ch.begin()+i,ch.begin()+j+1);
    }
}

int main(){
    // fixed seed so the customer data is same every run
    srand(7);
    cx[0]=50; cy[0]=50; dem[0]=0;
    for(int i=1;i<=C;i++){
        cx[i]=rand()%101;
        cy[i]=rand()%101;
        dem[i]=4+rand()%12;
    }
    srand(time(0));

    vector<int> base;
    for(int i=1;i<=C;i++) base.push_back(i);
    vector<vector<int>> pop(POP,base);
    for(auto &p:pop) random_shuffle(p.begin(),p.end());

    vector<int> best=pop[0];
    double first=cost(best);
    for(auto &p:pop) if(cost(p)<cost(best)) best=p;
    first=cost(best);

    for(int g=0;g<GEN;g++){
        vector<vector<int>> np;
        np.push_back(best);
        while(np.size()<POP){
            vector<int> a=pick(pop), b=pick(pop);
            vector<int> ch=orderCross(a,b);
            mutate(ch);
            np.push_back(ch);
        }
        pop=np;
        for(auto &p:pop) if(cost(p)<cost(best)) best=p;
        if(g%50==0) cout<<"Generation "<<g<<" : total energy = "<<cost(best)<<" kWh\n";
    }

    cout<<fixed<<setprecision(2);
    vector<vector<int>> rs=split(best);
    cout<<"\nOptimized delivery routes:\n";
    double total=0;
    for(int v=0;v<rs.size();v++){
        int load=0;
        for(int c:rs[v]) load+=dem[c];
        double e=routeEnergy(rs[v]);
        total+=e;
        cout<<"EV"<<v+1<<": Depot";
        for(int c:rs[v]) cout<<" -> C"<<c;
        cout<<" -> Depot | load "<<load<<"/"<<CAP<<" kg | energy "<<e<<" kWh ("<<(int)(e/BATT*100)<<"% battery)\n";
    }
    cout<<"\nVehicles used: "<<rs.size()<<" of "<<V<<"\n";
    cout<<"Energy of best random solution : "<<first<<" kWh\n";
    cout<<"Energy after GA optimization   : "<<total<<" kWh\n";
    return 0;
}
