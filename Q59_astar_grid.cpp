#include<bits/stdc++.h>
using namespace std;

// 0 = free, 1 = obstacle, S = start, G = goal
const int N=6;
char grid[N][N+1]={
    "S00010",
    "110100",
    "000001",
    "011100",
    "000101",
    "11000G"
};

struct Node{
    int f, g, r, c;
    bool operator>(const Node &o) const { return f>o.f; }
};

int main(){
    int sr=0,sc=0,gr=0,gc=0;
    for(int i=0;i<N;i++)
        for(int j=0;j<N;j++){
            if(grid[i][j]=='S'){ sr=i; sc=j; }
            if(grid[i][j]=='G'){ gr=i; gc=j; }
        }

    int g[N][N];
    pair<int,int> par[N][N];
    bool closed[N][N]={{false}};
    for(int i=0;i<N;i++) for(int j=0;j<N;j++){ g[i][j]=INT_MAX; par[i][j]={-1,-1}; }

    // min heap on f = g + h
    priority_queue<Node,vector<Node>,greater<Node>> open;
    g[sr][sc]=0;
    open.push({abs(sr-gr)+abs(sc-gc),0,sr,sc});

    int dr[4]={-1,1,0,0};    // up, down, left, right
    int dc[4]={0,0,-1,1};
    int expanded=0;

    while(!open.empty()){
        Node cur=open.top(); open.pop();
        if(closed[cur.r][cur.c]) continue;
        closed[cur.r][cur.c]=true;
        expanded++;
        if(cur.r==gr && cur.c==gc) break;

        for(int k=0;k<4;k++){
            int nr=cur.r+dr[k], nc=cur.c+dc[k];
            if(nr<0||nr>=N||nc<0||nc>=N) continue;
            if(grid[nr][nc]=='1' || closed[nr][nc]) continue;
            int ng=cur.g+1;
            if(ng<g[nr][nc]){
                g[nr][nc]=ng;
                par[nr][nc]={cur.r,cur.c};
                int h=abs(nr-gr)+abs(nc-gc);   // manhattan distance
                open.push({ng+h,ng,nr,nc});
            }
        }
    }

    if(g[gr][gc]==INT_MAX){
        cout<<"No path from S to G\n";
        return 0;
    }

    vector<pair<int,int>> path;
    for(pair<int,int> p={gr,gc}; p.first!=-1; p=par[p.first][p.second]) path.push_back(p);
    reverse(path.begin(),path.end());

    cout<<"Path found by A*:\n";
    for(int i=0;i<path.size();i++){
        cout<<"("<<path[i].first<<","<<path[i].second<<")";
        if(i+1<path.size()) cout<<" -> ";
    }
    cout<<"\n\n";
    for(auto &p:path)
        if(grid[p.first][p.second]=='0') grid[p.first][p.second]='*';
    for(int i=0;i<N;i++){
        for(int j=0;j<N;j++) cout<<grid[i][j]<<" ";
        cout<<"\n";
    }
    cout<<"\nPath cost = "<<g[gr][gc]<<" moves, cells expanded = "<<expanded<<"\n";
    return 0;
}
