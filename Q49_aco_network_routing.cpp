#include<bits/stdc++.h>
using namespace std;

const int N=10, SRC=0, DST=9;
int cost[N][N], delay[N][N];
double tau[N][N];

const int ANTS=12, IT=60;
const double ALPHA=1, BETA=2, RHO=0.4, Q=20;

double rnd(){ return (double)rand()/RAND_MAX; }

void addLink(int a,int b,int c,int d){
    cost[a][b]=cost[b][a]=c;
    delay[a][b]=delay[b][a]=d;
}

int pathCost(vector<int> &p){
    int s=0;
    for(int i=0;i+1<p.size();i++) s+=cost[p[i]][p[i+1]];
    return s;
}

vector<int> antRoute(){
    vector<int> path(1,SRC);
    vector<bool> vis(N,false);
    vis[SRC]=true;
    int u=SRC;
    while(u!=DST){
        double p[N], sum=0;
        for(int v=0;v<N;v++){
            p[v]=0;
            if(cost[u][v] && !vis[v]){
                p[v]=pow(tau[u][v],ALPHA)*pow(1.0/cost[u][v],BETA);   // heuristic = 1/link cost
                sum+=p[v];
            }
        }
        if(sum==0) return vector<int>();   // dead end, this ant fails
        double r=rnd()*sum;
        int nxt=-1;
        for(int v=0;v<N;v++){
            if(p[v]==0) continue;
            nxt=v;
            r-=p[v];
            if(r<=0) break;
        }
        u=nxt;
        vis[u]=true;
        path.push_back(u);
    }
    return path;
}

int main(){
    srand(time(0));
    addLink(0,1,4,3); addLink(0,2,2,6); addLink(0,3,7,2);
    addLink(1,4,5,2); addLink(1,2,1,1);
    addLink(2,5,9,4); addLink(2,3,3,3);
    addLink(3,6,4,2); addLink(3,5,6,5);
    addLink(4,7,3,4); addLink(4,5,2,2);
    addLink(5,7,6,1); addLink(5,8,3,6);
    addLink(6,8,5,2); addLink(6,9,9,3);
    addLink(7,9,5,2); addLink(8,9,2,4);

    for(int i=0;i<N;i++) for(int j=0;j<N;j++) tau[i][j]=1.0;

    vector<int> best;
    int bestC=INT_MAX;
    for(int it=0;it<IT;it++){
        vector<vector<int>> ok;
        for(int k=0;k<ANTS;k++){
            vector<int> p=antRoute();
            if(p.empty()) continue;
            ok.push_back(p);
            if(pathCost(p)<bestC){ bestC=pathCost(p); best=p; }
        }
        for(int i=0;i<N;i++) for(int j=0;j<N;j++) tau[i][j]*=(1-RHO);
        // only successful paths add pheromone
        for(auto &p:ok)
            for(int i=0;i+1<p.size();i++){
                tau[p[i]][p[i+1]]+=Q/pathCost(p);
                tau[p[i+1]][p[i]]+=Q/pathCost(p);
            }
        if(it%10==0) cout<<"Iteration "<<it<<" best cost = "<<bestC<<"\n";
    }

    int dl=0;
    cout<<"\nOptimized network path: ";
    for(int i=0;i<best.size();i++){
        cout<<"R"<<best[i];
        if(i+1<best.size()){ cout<<" -> "; dl+=delay[best[i]][best[i+1]]; }
    }
    cout<<"\nTotal routing cost = "<<bestC<<"  (delay "<<dl<<" ms)\n";
    return 0;
}
