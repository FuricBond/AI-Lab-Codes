#include<bits/stdc++.h>
using namespace std;

const int N=10, SRC=0, DST=9;
int cost[N][N], delay[N][N];

const int P=30, IT=100;
const double w=0.7, c1=1.5, c2=1.5;
double x[P][N], v[P][N], pb[P][N], pbf[P];
double gb[N], gbf=1e18;

double rnd(){ return (double)rand()/RAND_MAX; }

void addLink(int a,int b,int c,int d){
    cost[a][b]=cost[b][a]=c;
    delay[a][b]=delay[b][a]=d;
}

// particle = priority of each router.
// start at SRC and always move to the unvisited neighbour with highest priority.
// this way every path uses only real links
vector<int> decode(double pr[]){
    vector<int> path;
    vector<bool> vis(N,false);
    int u=SRC;
    path.push_back(u);
    vis[u]=true;
    while(u!=DST){
        int nxt=-1;
        for(int k=0;k<N;k++)
            if(cost[u][k] && !vis[k] && (nxt==-1 || pr[k]>pr[nxt])) nxt=k;
        if(nxt==-1) break;   // dead end
        u=nxt;
        vis[u]=true;
        path.push_back(u);
    }
    return path;
}

double fitness(double pr[]){
    vector<int> p=decode(pr);
    if(p.back()!=DST) return 1000;
    double f=0;
    for(int i=0;i+1<p.size();i++) f+=cost[p[i]][p[i+1]]+0.5*delay[p[i]][p[i+1]];
    return f;
}

int main(){
    srand(time(0));
    // (cost, delay in ms)
    addLink(0,1,4,3); addLink(0,2,2,6); addLink(0,3,7,2);
    addLink(1,4,5,2); addLink(1,2,1,1);
    addLink(2,5,9,4); addLink(2,3,3,3);
    addLink(3,6,4,2); addLink(3,5,6,5);
    addLink(4,7,3,4); addLink(4,5,2,2);
    addLink(5,7,6,1); addLink(5,8,3,6);
    addLink(6,8,5,2); addLink(6,9,9,3);
    addLink(7,9,5,2); addLink(8,9,2,4);

    for(int i=0;i<P;i++){
        for(int d=0;d<N;d++){ x[i][d]=rnd(); v[i][d]=0; pb[i][d]=x[i][d]; }
        pbf[i]=fitness(x[i]);
        if(pbf[i]<gbf){ gbf=pbf[i]; for(int d=0;d<N;d++) gb[d]=x[i][d]; }
    }

    for(int it=0;it<IT;it++){
        for(int i=0;i<P;i++){
            for(int d=0;d<N;d++){
                v[i][d]=w*v[i][d]+c1*rnd()*(pb[i][d]-x[i][d])+c2*rnd()*(gb[d]-x[i][d]);
                x[i][d]+=v[i][d];
                x[i][d]=max(0.0,min(1.0,x[i][d]));
            }
            double f=fitness(x[i]);
            if(f<pbf[i]){ pbf[i]=f; for(int d=0;d<N;d++) pb[i][d]=x[i][d]; }
            if(f<gbf){ gbf=f; for(int d=0;d<N;d++) gb[d]=x[i][d]; }
        }
        if(it%20==0) cout<<"Iteration "<<it<<" best fitness = "<<gbf<<"\n";
    }

    vector<int> best=decode(gb);
    int tc=0, td=0;
    cout<<"\nBest routing path: ";
    for(int i=0;i<best.size();i++){
        cout<<"R"<<best[i];
        if(i+1<best.size()){
            cout<<" -> ";
            tc+=cost[best[i]][best[i+1]];
            td+=delay[best[i]][best[i+1]];
        }
    }
    cout<<"\nTotal cost = "<<tc<<", total delay = "<<td<<" ms\n";
    cout<<"Fitness (cost + 0.5*delay) = "<<gbf<<"\n";
    return 0;
}
