#include<bits/stdc++.h>
using namespace std;

// 0 = free, 1 = obstacle
const int N=6;
char grid[N][N+1]={
    "S00010",
    "110100",
    "000001",
    "011100",
    "000101",
    "11000G"
};

int sr,sc,gr,gc;
int h(int r,int c){ return abs(r-gr)+abs(c-gc); }

int main(){
    for(int i=0;i<N;i++)
        for(int j=0;j<N;j++){
            if(grid[i][j]=='S'){ sr=i; sc=j; }
            if(grid[i][j]=='G'){ gr=i; gc=j; }
        }

    bool vis[N][N]={{false}};
    pair<int,int> par[N][N];
    for(int i=0;i<N;i++) for(int j=0;j<N;j++) par[i][j]={-1,-1};

    // best first: open list ordered only by h(n)
    // stored as (h, (row, col))
    priority_queue<pair<int,pair<int,int>>, vector<pair<int,pair<int,int>>>, greater<pair<int,pair<int,int>>>> pq;
    pq.push({h(sr,sc),{sr,sc}});
    vis[sr][sc]=true;

    int dr[4]={-1,1,0,0}, dc[4]={0,0,-1,1};
    bool found=false;
    int steps=0;

    while(!pq.empty()){
        int r=pq.top().second.first, c=pq.top().second.second;
        pq.pop();
        steps++;
        cout<<"Visit ("<<r<<","<<c<<") h="<<h(r,c)<<"\n";
        if(r==gr && c==gc){ found=true; break; }
        for(int k=0;k<4;k++){
            int nr=r+dr[k], nc=c+dc[k];
            if(nr<0||nr>=N||nc<0||nc>=N) continue;
            if(grid[nr][nc]=='1' || vis[nr][nc]) continue;
            vis[nr][nc]=true;
            par[nr][nc]={r,c};
            pq.push({h(nr,nc),{nr,nc}});
        }
    }

    if(!found){
        cout<<"No path\n";
        return 0;
    }

    vector<pair<int,int>> path;
    int r=gr, c=gc;
    while(r!=-1){
        path.push_back({r,c});
        pair<int,int> p=par[r][c];
        r=p.first; c=p.second;
    }
    reverse(path.begin(),path.end());

    cout<<"\nPath: ";
    for(int i=0;i<path.size();i++){
        cout<<"("<<path[i].first<<","<<path[i].second<<")";
        if(i+1<path.size()) cout<<"->";
    }
    cout<<"\n\n";
    for(auto &p:path)
        if(grid[p.first][p.second]=='0') grid[p.first][p.second]='*';
    for(int i=0;i<N;i++){
        for(int j=0;j<N;j++) cout<<grid[i][j]<<" ";
        cout<<"\n";
    }
    cout<<"\nPath length = "<<path.size()-1<<" moves, nodes visited = "<<steps<<"\n";
    return 0;
}
