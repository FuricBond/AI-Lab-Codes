#include<bits/stdc++.h>
using namespace std;

const int N=10;
string jn[N]={"Reservoir","J1","J2","J3","J4","J5","Green Park","J6","J7","J8"};
vector<int> adj[N];   // pipeline u -> v (water flows one way)

void addPipe(int u,int v){
    adj[u].push_back(v);
}

void printPath(int par[],int d){
    vector<int> p;
    for(int v=d;v!=-1;v=par[v]) p.push_back(v);
    reverse(p.begin(),p.end());
    for(int i=0;i<p.size();i++){
        cout<<jn[p[i]];
        if(i+1<p.size()) cout<<" -> ";
    }
    cout<<"\n";
}

bool vis2[N];
int par2[N];
vector<int> dorder;

void dfs(int u){
    vis2[u]=true;
    dorder.push_back(u);
    for(int v:adj[u])
        if(!vis2[v]){
            par2[v]=u;
            dfs(v);
        }
}

int main(){
    addPipe(0,1); addPipe(0,2);
    addPipe(1,3); addPipe(2,4);
    addPipe(3,5); addPipe(4,5); addPipe(4,1);
    addPipe(5,6);
    addPipe(7,8); addPipe(8,6);   // J6, J7 feed the colony but nothing reaches them
    // J8 is not connected to anything

    int s=0, d=6;

    // BFS
    bool vis[N]={false};
    int par[N];
    for(int i=0;i<N;i++) par[i]=-1;
    vector<int> border;
    queue<int> q;
    q.push(s); vis[s]=true;
    while(!q.empty()){
        int u=q.front(); q.pop();
        border.push_back(u);
        for(int v:adj[u])
            if(!vis[v]){ vis[v]=true; par[v]=u; q.push(v); }
    }

    cout<<"BFS visited junctions: ";
    for(int x:border) cout<<jn[x]<<"  ";
    cout<<"\n";
    if(vis[d]){
        cout<<"Water CAN reach "<<jn[d]<<"\nBFS path: ";
        printPath(par,d);
    }
    else cout<<"Water can NOT reach "<<jn[d]<<"\n";

    // DFS
    for(int i=0;i<N;i++){ vis2[i]=false; par2[i]=-1; }
    dfs(s);
    cout<<"\nDFS visited junctions: ";
    for(int x:dorder) cout<<jn[x]<<"  ";
    cout<<"\n";
    if(vis2[d]){
        cout<<"DFS path: ";
        printPath(par2,d);
    }

    cout<<"\nUnreachable junctions from "<<jn[s]<<": ";
    bool any=false;
    for(int i=0;i<N;i++)
        if(!vis[i]){ cout<<jn[i]<<"  "; any=true; }
    if(!any) cout<<"none";
    cout<<"\n";
    return 0;
}
