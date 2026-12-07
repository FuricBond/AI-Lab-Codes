#include<bits/stdc++.h>
using namespace std;

// Q6 (second part): warehouse robot, A* on a grid with obstacles
const int R=5, C=6;
char grid[R][C+1]={
    "S..#..",
    ".#.#..",
    ".#...#",
    ".###..",
    "...#.G"
};

int sr,sc,gr,gc;
int g[R][C];
bool inOpen[R][C], inClosed[R][C];
pair<int,int> par[R][C];

int h(int r,int c){ return abs(r-gr)+abs(c-gc); }   // manhattan distance

int main(){
    for(int i=0;i<R;i++)
        for(int j=0;j<C;j++){
            if(grid[i][j]=='S'){ sr=i; sc=j; }
            if(grid[i][j]=='G'){ gr=i; gc=j; }
            g[i][j]=1e9;
            par[i][j]={-1,-1};
        }

    vector<pair<int,int>> open, closed;
    g[sr][sc]=0;
    open.push_back({sr,sc});
    inOpen[sr][sc]=true;

    int dr[4]={-1,1,0,0};
    int dc[4]={0,0,-1,1};
    int it=0;
    bool found=false;

    while(!open.empty()){
        it++;
        int k=0;
        for(int i=1;i<open.size();i++){
            int r=open[i].first, c=open[i].second;
            int r2=open[k].first, c2=open[k].second;
            if(g[r][c]+h(r,c) < g[r2][c2]+h(r2,c2)) k=i;
        }
        int r=open[k].first, c=open[k].second;
        open.erase(open.begin()+k);
        inOpen[r][c]=false;
        inClosed[r][c]=true;
        closed.push_back({r,c});

        if(r==gr && c==gc) found=true;
        else{
            for(int d=0;d<4;d++){
                int nr=r+dr[d], nc=c+dc[d];
                if(nr<0||nr>=R||nc<0||nc>=C) continue;
                if(grid[nr][nc]=='#' || inClosed[nr][nc]) continue;
                if(g[r][c]+1 < g[nr][nc]){
                    g[nr][nc]=g[r][c]+1;
                    par[nr][nc]={r,c};
                    if(!inOpen[nr][nc]){ open.push_back({nr,nc}); inOpen[nr][nc]=true; }
                }
            }
        }

        cout<<"Iteration "<<it<<": expand ("<<r<<","<<c<<")\n";
        cout<<"  OPEN  : ";
        for(auto p:open) cout<<"("<<p.first<<","<<p.second<<") f="<<g[p.first][p.second]+h(p.first,p.second)<<"  ";
        cout<<"\n  CLOSED: ";
        for(auto p:closed) cout<<"("<<p.first<<","<<p.second<<") ";
        cout<<"\n";
        if(found) break;
    }

    if(!found){
        cout<<"\nNo collision free path\n";
        return 0;
    }

    // mark path
    int r=par[gr][gc].first, c=par[gr][gc].second;
    while(!(r==sr && c==sc)){
        grid[r][c]='*';
        pair<int,int> p=par[r][c];
        r=p.first; c=p.second;
    }

    cout<<"\nGrid with optimal path (* = path, # = obstacle):\n";
    for(int i=0;i<R;i++){
        for(int j=0;j<C;j++) cout<<grid[i][j]<<" ";
        cout<<"\n";
    }
    cout<<"Path length = "<<g[gr][gc]<<" moves\n";
    return 0;
}
