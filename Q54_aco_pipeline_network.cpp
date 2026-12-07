#include<bits/stdc++.h>
using namespace std;

const int N=8;
string nm[N]={"Reservoir","Area A","Area B","Area C","Area D","Area E","Area F","Area G"};
int cost[N][N];     // installation cost in lakhs (0 = pipe not possible)
double tau[N][N];

const int ANTS=10, IT=50;
const double ALPHA=1, BETA=2, RHO=0.3, Q=50;

double rnd(){ return (double)rand()/RAND_MAX; }

void pipeLine(int a,int b,int c){ cost[a][b]=cost[b][a]=c; }

// each ant grows a network from the reservoir, adding one pipe at a time
// (like Prim's method but the pipe is chosen by probability)
vector<pair<int,int>> buildNetwork(){
    vector<pair<int,int>> edges;
    vector<bool> in(N,false);
    in[0]=true;
    for(int step=1;step<N;step++){
        vector<pair<int,int>> cand;
        vector<double> p;
        double sum=0;
        for(int u=0;u<N;u++){
            if(!in[u]) continue;
            for(int v=0;v<N;v++){
                if(in[v] || cost[u][v]==0) continue;
                cand.push_back({u,v});
                p.push_back(pow(tau[u][v],ALPHA)*pow(1.0/cost[u][v],BETA));
                sum+=p.back();
            }
        }
        double r=rnd()*sum;
        int k=0;
        while(k<cand.size()-1 && r>p[k]){ r-=p[k]; k++; }
        edges.push_back(cand[k]);
        in[cand[k].second]=true;
    }
    return edges;
}

int total(vector<pair<int,int>> &e){
    int s=0;
    for(auto &x:e) s+=cost[x.first][x.second];
    return s;
}

int main(){
    srand(time(0));
    pipeLine(0,1,7); pipeLine(0,2,5); pipeLine(0,3,9);
    pipeLine(1,2,4); pipeLine(1,4,6);
    pipeLine(2,3,3); pipeLine(2,5,8);
    pipeLine(3,5,4); pipeLine(3,6,7);
    pipeLine(4,5,5); pipeLine(4,7,6);
    pipeLine(5,6,3); pipeLine(5,7,5);
    pipeLine(6,7,4);

    for(int i=0;i<N;i++) for(int j=0;j<N;j++) tau[i][j]=1;

    vector<pair<int,int>> best;
    int bestC=INT_MAX;
    for(int it=0;it<IT;it++){
        vector<vector<pair<int,int>>> nets;
        for(int k=0;k<ANTS;k++){
            nets.push_back(buildNetwork());
            int c=total(nets.back());
            if(c<bestC){ bestC=c; best=nets.back(); }
        }
        for(int i=0;i<N;i++) for(int j=0;j<N;j++) tau[i][j]*=(1-RHO);
        for(auto &e:nets){
            double add=Q/total(e);
            for(auto &x:e){
                tau[x.first][x.second]+=add;
                tau[x.second][x.first]+=add;
            }
        }
        if(it%10==0) cout<<"Iteration "<<it<<" lowest cost = "<<bestC<<" lakhs\n";
    }

    cout<<"\nOptimized pipeline network:\n";
    for(auto &x:best)
        cout<<"  "<<setw(10)<<left<<nm[x.first]<<" -- "<<setw(8)<<nm[x.second]<<" : "<<cost[x.first][x.second]<<" lakhs\n";
    cout<<"Total installation cost = "<<bestC<<" lakhs\n";
    return 0;
}
