#include<bits/stdc++.h>
using namespace std;

const int R=8, C=8;
string grid[R]={
    "S..#....",
    ".#.#.##.",
    ".#....#.",
    ".####.#.",
    "....#...",
    "###.###.",
    "......#.",
    ".####..G"
};
double tau[R][C];   // pheromone for moving into a cell
int sr,sc,gr,gc;

const int ANTS=20, IT=60, MAXSTEP=64;
const double ALPHA=1, BETA=2, RHO=0.3, Q=10;
int dr[4]={-1,1,0,0}, dc[4]={0,0,-1,1};

double rnd(){ return (double)rand()/RAND_MAX; }

bool freeCell(int r,int c){
    return r>=0 && r<R && c>=0 && c<C && grid[r][c]!='#';
}

vector<pair<int,int>> antWalk(){
    vector<pair<int,int>> path;
    bool vis[R][C]={{false}};
    int r=sr, c=sc;
    path.push_back({r,c});
    vis[r][c]=true;
    while(!(r==gr && c==gc) && path.size()<MAXSTEP){
        double p[4]={0}, sum=0;
        for(int k=0;k<4;k++){
            int nr=r+dr[k], nc=c+dc[k];
            if(!freeCell(nr,nc) || vis[nr][nc]) continue;
            double h=1.0/(abs(nr-gr)+abs(nc-gc)+1);   // closer to goal = better
            p[k]=pow(tau[nr][nc],ALPHA)*pow(h,BETA);
            sum+=p[k];
        }
        if(sum==0) return vector<pair<int,int>>();   // stuck
        double x=rnd()*sum;
        int k=0;
        for(k=0;k<4;k++){
            if(p[k]==0) continue;
            x-=p[k];
            if(x<=0) break;
        }
        if(k==4){ k=3; while(p[k]==0) k--; }
        r+=dr[k]; c+=dc[k];
        vis[r][c]=true;
        path.push_back({r,c});
    }
    if(!(r==gr && c==gc)) return vector<pair<int,int>>();
    return path;
}

int main(){
    srand(time(0));
    for(int i=0;i<R;i++)
        for(int j=0;j<C;j++){
            tau[i][j]=1.0;
            if(grid[i][j]=='S'){ sr=i; sc=j; }
            if(grid[i][j]=='G'){ gr=i; gc=j; }
        }

    vector<pair<int,int>> best;
    for(int it=0;it<IT;it++){
        vector<vector<pair<int,int>>> good;
        for(int a=0;a<ANTS;a++){
            vector<pair<int,int>> p=antWalk();
            if(p.empty()) continue;
            good.push_back(p);
            if(best.empty() || p.size()<best.size()) best=p;
        }
        for(int i=0;i<R;i++) for(int j=0;j<C;j++) tau[i][j]*=(1-RHO);
        for(auto &p:good)
            for(auto &cell:p) tau[cell.first][cell.second]+=Q/p.size();
        if(it%10==0) cout<<"Iteration "<<it<<" : ants reached goal = "<<good.size()
                         <<", best length = "<<(best.empty() ? 0 : (int)best.size()-1)<<"\n";
    }

    if(best.empty()){
        cout<<"No path found\n";
        return 0;
    }
    for(auto &cell:best)
        if(grid[cell.first][cell.second]=='.') grid[cell.first][cell.second]='*';

    cout<<"\nWarehouse grid with robot path (* = path, # = obstacle):\n";
    for(int i=0;i<R;i++){
        for(int j=0;j<C;j++) cout<<grid[i][j]<<" ";
        cout<<"\n";
    }
    cout<<"Path length = "<<best.size()-1<<" moves\n";
    return 0;
}
