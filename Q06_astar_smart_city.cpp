#include<bits/stdc++.h>
using namespace std;

const int N=7;
string place[N]={"Station","Market","Park","Hospital","Mall","School","Airport"};
int h[N]={13,10,11,6,4,3,0};   // straight line distance to Airport
vector<pair<int,int>> adj[N];  // (neighbour, road distance)

void addRoad(int u,int v,int d){
    adj[u].push_back({v,d});
    adj[v].push_back({u,d});
}

int main(){
    addRoad(0,1,4); addRoad(0,2,3);
    addRoad(1,3,4); addRoad(1,4,7);
    addRoad(2,3,6); addRoad(2,4,8);
    addRoad(3,5,4); addRoad(3,6,9);
    addRoad(4,5,2); addRoad(5,6,3);

    int src=0, dst=6;
    int g[N], par[N];
    bool closed[N]={false};
    for(int i=0;i<N;i++){ g[i]=INT_MAX; par[i]=-1; }

    vector<int> open;
    vector<int> closedList;
    g[src]=0;
    open.push_back(src);

    int iter=0;
    while(!open.empty()){
        iter++;
        int best=0;
        for(int i=1;i<open.size();i++)
            if(g[open[i]]+h[open[i]] < g[open[best]]+h[open[best]]) best=i;
        int u=open[best];
        open.erase(open.begin()+best);
        closed[u]=true;
        closedList.push_back(u);

        if(u!=dst){
            for(auto e:adj[u]){
                int v=e.first, d=e.second;
                if(closed[v]) continue;
                if(g[u]+d < g[v]){
                    bool there = (g[v]!=INT_MAX);
                    g[v]=g[u]+d;
                    par[v]=u;
                    if(!there) open.push_back(v);
                }
            }
        }

        cout<<"Iteration "<<iter<<" (current = "<<place[u]<<")\n";
        cout<<"  OPEN  : ";
        for(int x:open) cout<<place[x]<<"(f="<<g[x]<<"+"<<h[x]<<"="<<g[x]+h[x]<<")  ";
        cout<<"\n  CLOSED: ";
        for(int x:closedList) cout<<place[x]<<"  ";
        cout<<"\n\n";

        if(u==dst) break;
    }

    if(!closed[dst]){
        cout<<"No route\n";
        return 0;
    }
    vector<int> path;
    for(int v=dst;v!=-1;v=par[v]) path.push_back(v);
    reverse(path.begin(),path.end());
    cout<<"Optimal route: ";
    for(int i=0;i<path.size();i++){
        cout<<place[path[i]];
        if(i+1<path.size()) cout<<" -> ";
    }
    cout<<"\nTotal distance = "<<g[dst]<<" km\n";
    return 0;
}
