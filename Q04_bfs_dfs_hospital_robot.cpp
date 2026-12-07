#include<bits/stdc++.h>
using namespace std;

const int N=10;
string loc[N]={"Pharmacy","Corridor A","Reception","Lift 1","Ward 1",
               "Ward 2","Corridor B","Lift 2","ICU","Room 305"};
vector<int> adj[N];

void join(int u,int v){
    adj[u].push_back(v);
    adj[v].push_back(u);
}

void printList(vector<int> &v){
    for(int i=0;i<v.size();i++){
        cout<<loc[v[i]];
        if(i+1<v.size()) cout<<" -> ";
    }
    cout<<"\n";
}

vector<int> getPath(int par[],int d){
    vector<int> p;
    for(int v=d;v!=-1;v=par[v]) p.push_back(v);
    reverse(p.begin(),p.end());
    return p;
}

int main(){
    join(0,1); join(0,2);
    join(1,3); join(1,4);
    join(2,7); join(2,5);
    join(4,5);
    join(3,6);
    join(6,9);
    join(7,8); join(8,6);

    int s=0, d=9;
    cout<<"Robot has to go from "<<loc[s]<<" to "<<loc[d]<<"\n\n";

    // ---- BFS ----
    bool vis[N]={false};
    int par[N];
    for(int i=0;i<N;i++) par[i]=-1;
    vector<int> order;
    queue<int> q;
    q.push(s); vis[s]=true;
    while(!q.empty()){
        int u=q.front(); q.pop();
        order.push_back(u);
        if(u==d) break;
        for(int v:adj[u])
            if(!vis[v]){ vis[v]=true; par[v]=u; q.push(v); }
    }
    vector<int> bfsPath=getPath(par,d);
    int bfsCount=order.size();
    cout<<"BFS visited  : "; printList(order);
    cout<<"BFS route    : "; printList(bfsPath);

    // ---- DFS (using stack) ----
    bool seen[N]={false};
    int par2[N];
    for(int i=0;i<N;i++) par2[i]=-1;
    vector<int> order2;
    stack<int> st;
    st.push(s);
    while(!st.empty()){
        int u=st.top(); st.pop();
        if(seen[u]) continue;
        seen[u]=true;
        order2.push_back(u);
        if(u==d) break;
        // push in reverse so the first neighbour is explored first
        for(int i=adj[u].size()-1;i>=0;i--){
            int v=adj[u][i];
            if(!seen[v]){ par2[v]=u; st.push(v); }
        }
    }
    vector<int> dfsPath=getPath(par2,d);
    int dfsCount=order2.size();
    cout<<"\nDFS visited  : "; printList(order2);
    cout<<"DFS route    : "; printList(dfsPath);

    cout<<"\nNodes explored by BFS = "<<bfsCount<<", route length = "<<bfsPath.size()-1<<"\n";
    cout<<"Nodes explored by DFS = "<<dfsCount<<", route length = "<<dfsPath.size()-1<<"\n";
    if(bfsCount<dfsCount) cout<<"BFS explored fewer locations\n";
    else if(dfsCount<bfsCount) cout<<"DFS explored fewer locations\n";
    else cout<<"Both explored same number of locations\n";
    return 0;
}
