#include<bits/stdc++.h>
using namespace std;

const int N=8;
string nm[N]={"S","A","B","C","D","E","F","G"};
double X[N]={0,2,1,4,3,6,5,7};   // gps coordinates in km
double Y[N]={0,1,3,2,5,4,6,7};
int t[N][N];   // travel time in minutes, 0 = no road

void road(int u,int v,int w){
    t[u][v]=w;
    t[v][u]=w;
}

// straight line distance to goal. ambulance max speed is 1 km/min
// so this value is never more than the real time (admissible)
double h(int u,int g){
    return sqrt((X[u]-X[g])*(X[u]-X[g]) + (Y[u]-Y[g])*(Y[u]-Y[g]));
}

int main(){
    road(0,1,3); road(0,2,4);
    road(1,3,3); road(2,3,4); road(2,4,3);
    road(3,4,6); road(3,5,4); road(4,5,5);
    road(4,6,3); road(5,7,4); road(6,7,3);

    int s=0, goal=7;
    double g[N];
    int par[N];
    bool inOpen[N]={false}, inClosed[N]={false};
    for(int i=0;i<N;i++){ g[i]=1e9; par[i]=-1; }

    vector<int> open, closed;
    g[s]=0;
    open.push_back(s);
    inOpen[s]=true;

    cout<<fixed<<setprecision(2);
    cout<<"Ambulance station = "<<nm[s]<<", accident site = "<<nm[goal]<<"\n";

    int it=0;
    while(!open.empty()){
        it++;
        // pick node with smallest f = g + h
        int k=0;
        for(int i=1;i<open.size();i++)
            if(g[open[i]]+h(open[i],goal) < g[open[k]]+h(open[k],goal)) k=i;
        int cur=open[k];
        open.erase(open.begin()+k);
        inOpen[cur]=false;
        closed.push_back(cur);
        inClosed[cur]=true;

        if(cur!=goal){
            for(int v=0;v<N;v++){
                if(t[cur][v]==0 || inClosed[v]) continue;
                double ng=g[cur]+t[cur][v];
                if(ng<g[v]){
                    g[v]=ng;
                    par[v]=cur;
                    if(!inOpen[v]){ open.push_back(v); inOpen[v]=true; }
                }
            }
        }

        cout<<"\nIteration "<<it<<" : expanded "<<nm[cur]<<"\n";
        cout<<"OPEN   = { ";
        for(int x:open) cout<<nm[x]<<"[g="<<g[x]<<" h="<<h(x,goal)<<" f="<<g[x]+h(x,goal)<<"] ";
        cout<<"}\nCLOSED = { ";
        for(int x:closed) cout<<nm[x]<<" ";
        cout<<"}\n";

        if(cur==goal) break;
    }

    if(!inClosed[goal]){
        cout<<"\nNo route found\n";
        return 0;
    }

    vector<int> path;
    for(int v=goal;v!=-1;v=par[v]) path.push_back(v);
    reverse(path.begin(),path.end());

    cout<<"\nFastest route : ";
    for(int i=0;i<path.size();i++){
        cout<<nm[path[i]];
        if(i+1<path.size()) cout<<" -> ";
    }
    cout<<"\nTotal travel time = "<<g[goal]<<" minutes\n";
    return 0;
}
