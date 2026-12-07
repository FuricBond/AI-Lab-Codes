#include<bits/stdc++.h>
using namespace std;

const int N=10, SRC=0, DST=9;
string node[N]={"Hospital","I1","I2","I3","I4","I5","I6","I7","I8","Emergency"};
int t[N][N];       // travel time in minutes (0 = no road)
double tau[N][N];

const int ANTS=20, IT=60;
const double ALPHA=1, BETA=1, RHO=0.1, Q=10;

double rnd(){ return (double)rand()/RAND_MAX; }

void road(int a,int b,int m){ t[a][b]=t[b][a]=m; }

// one ant walks from hospital to the emergency spot (empty path if it gets stuck)
vector<int> walk(){
    vector<int> path;
    vector<bool> vis(N,false);
    int cur=SRC;
    path.push_back(cur);
    vis[cur]=true;
    while(cur!=DST){
        vector<int> nb;
        vector<double> p;
        double sum=0;
        for(int j=0;j<N;j++)
            if(t[cur][j] && !vis[j]){
                nb.push_back(j);
                p.push_back(pow(tau[cur][j],ALPHA)*pow(1.0/t[cur][j],BETA));
                sum+=p.back();
            }
        if(nb.empty()) return vector<int>();
        double r=rnd()*sum;
        int k=0;
        while(k<nb.size()-1 && r>p[k]){ r-=p[k]; k++; }
        cur=nb[k];
        vis[cur]=true;
        path.push_back(cur);
    }
    return path;
}

int timeOf(vector<int> &p){
    int s=0;
    for(int i=0;i+1<p.size();i++) s+=t[p[i]][p[i+1]];
    return s;
}

int main(){
    srand(time(0));
    road(0,1,4); road(0,2,3); road(0,3,6);
    road(1,4,5); road(1,2,2);
    road(2,5,7); road(2,3,4);
    road(3,6,3);
    road(4,7,4); road(4,5,3);
    road(5,7,5); road(5,8,4);
    road(6,8,6); road(6,9,10);
    road(7,9,3); road(8,9,4);

    for(int i=0;i<N;i++) for(int j=0;j<N;j++) tau[i][j]=1.0;

    vector<int> best;
    int bestT=INT_MAX;
    for(int it=0;it<IT;it++){
        vector<vector<int>> paths;
        for(int k=0;k<ANTS;k++){
            vector<int> p=walk();
            if(p.empty()) continue;
            paths.push_back(p);
            if(timeOf(p)<bestT){ bestT=timeOf(p); best=p; }
        }
        for(int i=0;i<N;i++) for(int j=0;j<N;j++) tau[i][j]*=(1-RHO);
        for(auto &p:paths){
            double dep=Q/timeOf(p);
            for(int i=0;i+1<p.size();i++){
                tau[p[i]][p[i+1]]+=dep;
                tau[p[i+1]][p[i]]+=dep;
            }
        }
        if(it%10==0) cout<<"Iteration "<<it<<" best time = "<<bestT<<" min\n";
    }

    cout<<"\nOptimized ambulance route: ";
    for(int i=0;i<best.size();i++){
        cout<<node[best[i]];
        if(i+1<best.size()) cout<<" -> ";
    }
    cout<<"\nEstimated travelling time = "<<bestT<<" minutes\n";
    return 0;
}
