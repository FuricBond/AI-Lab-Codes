#include<bits/stdc++.h>
using namespace std;

const int N=8;
string bld[N]={"Library","Admin Block","CSE Block","Mech Block","Canteen","Hostel","Auditorium","Main Ground"};
vector<int> adj[N];

void corridor(int u,int v){
    adj[u].push_back(v);
    adj[v].push_back(u);
}

vector<int> makePath(int par[],int d){
    vector<int> p;
    for(int v=d;v!=-1;v=par[v]) p.push_back(v);
    reverse(p.begin(),p.end());
    return p;
}

void show(vector<int> &v){
    for(int i=0;i<v.size();i++){
        cout<<bld[v[i]];
        if(i+1<v.size()) cout<<" -> ";
    }
    cout<<"\n";
}

vector<int> bfs(int s,int d,vector<int> &order){
    bool vis[N]={false};
    int par[N];
    for(int i=0;i<N;i++) par[i]=-1;

    queue<int> q;
    q.push(s);
    vis[s]=true;
    while(!q.empty()){
        int u=q.front(); q.pop();
        order.push_back(u);
        if(u==d) return makePath(par,d);
        for(int v:adj[u])
            if(!vis[v]){
                vis[v]=true;
                par[v]=u;
                q.push(v);
            }
    }
    return vector<int>();
}

bool vis2[N];
int par2[N];

bool dfs(int u,int d,vector<int> &order){
    vis2[u]=true;
    order.push_back(u);
    if(u==d) return true;
    for(int v:adj[u])
        if(!vis2[v]){
            par2[v]=u;
            if(dfs(v,d,order)) return true;
        }
    return false;
}

int main(){
    corridor(2,0);   // CSE - Library
    corridor(2,1);   // CSE - Admin
    corridor(2,3);   // CSE - Mech
    corridor(0,4);   // Library - Canteen
    corridor(4,5);   // Canteen - Hostel
    corridor(5,6);   // Hostel - Auditorium
    corridor(6,7);   // Auditorium - Ground
    corridor(1,7);   // Admin - Ground
    corridor(3,6);   // Mech - Auditorium

    int s=2, d=7;
    cout<<"Fire in "<<bld[s]<<". Safe assembly point: "<<bld[d]<<"\n\n";

    vector<int> o1;
    vector<int> p1=bfs(s,d,o1);
    cout<<"BFS buildings visited : "; show(o1);
    cout<<"BFS evacuation path   : "; show(p1);
    cout<<"Number of edges       : "<<p1.size()-1<<"\n\n";

    vector<int> o2;
    for(int i=0;i<N;i++) par2[i]=-1;
    dfs(s,d,o2);
    vector<int> p2=makePath(par2,d);
    cout<<"DFS buildings visited : "; show(o2);
    cout<<"DFS evacuation path   : "; show(p2);
    cout<<"Number of edges       : "<<p2.size()-1<<"\n\n";

    cout<<"Comparison:\n";
    cout<<"BFS path length = "<<p1.size()-1<<" edges, DFS path length = "<<p2.size()-1<<" edges\n";
    if(p1.size()<p2.size())
        cout<<"BFS gives the shorter path (BFS always finds the path with the fewest edges)\n";
    else if(p2.size()<p1.size())
        cout<<"DFS gave the shorter path this time\n";
    else
        cout<<"Both found paths of same length\n";
    return 0;
}
