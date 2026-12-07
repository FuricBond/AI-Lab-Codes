#include<bits/stdc++.h>
using namespace std;

const int N=9, SRC=0, DST=8;
string nm[N]={"Start","A","B","CS1","C","D","CS2","E","Destination"};
bool charger[N]={0,0,0,1,0,0,1,0,0};    // charging stations
int dist[N][N];                         // km
double kwh[N][N];                       // energy needed on that road
const double BATTERY=20;                // kWh (full charge)

double tau[N][N];
const int ANTS=30, IT=60;
const double ALPHA=0.5, BETA=1, RHO=0.2, Q=100, ELITE=3;

double rnd(){ return (double)rand()/RAND_MAX; }

void road(int a,int b,int km,double perKm){
    dist[a][b]=dist[b][a]=km;
    kwh[a][b]=kwh[b][a]=km*perKm;
}

// ant moves only on roads it has enough battery for,
// battery becomes full again at a charging station
vector<int> antRoute(){
    vector<int> path(1,SRC);
    vector<bool> vis(N,false);
    vis[SRC]=true;
    int u=SRC;
    double bat=BATTERY;
    while(u!=DST){
        double p[N], sum=0;
        for(int v=0;v<N;v++){
            p[v]=0;
            if(dist[u][v] && !vis[v] && kwh[u][v]<=bat){
                p[v]=pow(tau[u][v],ALPHA)*pow(1.0/dist[u][v],BETA);
                sum+=p[v];
            }
        }
        if(sum==0) return vector<int>();   // battery would run out
        double r=rnd()*sum;
        int nxt=-1;
        for(int v=0;v<N;v++){
            if(p[v]==0) continue;
            nxt=v; r-=p[v];
            if(r<=0) break;
        }
        bat-=kwh[u][nxt];
        u=nxt;
        vis[u]=true;
        path.push_back(u);
        if(charger[u]) bat=BATTERY;
    }
    return path;
}

int length(vector<int> &p){
    int s=0;
    for(int i=0;i+1<p.size();i++) s+=dist[p[i]][p[i+1]];
    return s;
}

int main(){
    srand(time(0));
    road(0,1,30,0.2); road(0,2,45,0.2);
    road(1,3,25,0.2); road(1,4,50,0.25);   // 1-4 is a hilly road
    road(2,3,20,0.2); road(2,5,40,0.2);
    road(3,4,30,0.2); road(3,6,45,0.2);
    road(4,7,35,0.2); road(4,8,58,0.2);
    road(5,6,25,0.2); road(5,8,70,0.25);
    road(6,7,20,0.2); road(6,8,40,0.2);
    road(7,8,30,0.2);

    for(int i=0;i<N;i++) for(int j=0;j<N;j++) tau[i][j]=1;

    vector<int> best;
    int bestL=INT_MAX;
    for(int it=0;it<IT;it++){
        vector<vector<int>> ok;
        for(int k=0;k<ANTS;k++){
            vector<int> p=antRoute();
            if(p.empty()) continue;
            ok.push_back(p);
            if(length(p)<bestL){ bestL=length(p); best=p; }
        }
        for(int i=0;i<N;i++) for(int j=0;j<N;j++) tau[i][j]*=(1-RHO);
        for(auto &p:ok)
            for(int i=0;i+1<p.size();i++){
                tau[p[i]][p[i+1]]+=Q/length(p);
                tau[p[i+1]][p[i]]+=Q/length(p);
            }
        // elitist ant: best route so far gets extra pheromone
        for(int i=0;i+1<best.size();i++){
            tau[best[i]][best[i+1]]+=ELITE*Q/bestL;
            tau[best[i+1]][best[i]]+=ELITE*Q/bestL;
        }
        if(it%10==0) cout<<"Iteration "<<it<<" feasible ants = "<<ok.size()<<", best distance = "<<bestL<<" km\n";
    }

    cout<<fixed<<setprecision(1);
    cout<<"\nBest feasible EV route (battery "<<BATTERY<<" kWh):\n";
    double bat=BATTERY, used=0;
    cout<<"  "<<nm[best[0]]<<"  battery "<<bat<<"\n";
    for(int i=1;i<best.size();i++){
        double e=kwh[best[i-1]][best[i]];
        bat-=e; used+=e;
        cout<<"  -> "<<nm[best[i]]<<" ("<<dist[best[i-1]][best[i]]<<" km)  battery "<<bat;
        if(charger[best[i]]){ cout<<"  [charge to "<<BATTERY<<"]"; bat=BATTERY; }
        cout<<"\n";
    }
    cout<<"Total distance = "<<bestL<<" km, energy used = "<<used<<" kWh\n";
    cout<<"(Start->A->C->Destination is only 138 km but needs 30.1 kWh, more than a full battery)\n";
    return 0;
}
