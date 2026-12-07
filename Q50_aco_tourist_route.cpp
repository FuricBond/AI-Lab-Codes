#include<bits/stdc++.h>
using namespace std;

const int N=9;
string place[N]={"Hotel","Red Fort","Jama Masjid","Chandni Chowk","India Gate",
                 "Humayun Tomb","Lotus Temple","Qutub Minar","Akshardham"};
// road distance in km
int d[N][N]={
    { 0, 6, 5, 6, 4, 8,12,16, 9},
    { 6, 0, 1, 1, 7,10,15,21, 7},
    { 5, 1, 0, 1, 6, 9,15,20, 8},
    { 6, 1, 1, 0, 7,11,16,21, 9},
    { 4, 7, 6, 7, 0, 4, 9,15, 6},
    { 8,10, 9,11, 4, 0, 6,14, 5},
    {12,15,15,16, 9, 6, 0,10,11},
    {16,21,20,21,15,14,10, 0,20},
    { 9, 7, 8, 9, 6, 5,11,20, 0}
};
double tau[N][N];

const int ANTS=10, IT=80;
const double ALPHA=1, BETA=2, RHO=0.4, Q=50;

double rnd(){ return (double)rand()/RAND_MAX; }

int length(vector<int> &t){
    int s=0;
    for(int i=0;i<N;i++) s+=d[t[i]][t[(i+1)%N]];
    return s;
}

int main(){
    srand(time(0));
    for(int i=0;i<N;i++) for(int j=0;j<N;j++) tau[i][j]=1;

    vector<int> best;
    int bestL=INT_MAX;

    for(int it=0;it<IT;it++){
        vector<vector<int>> all;
        for(int k=0;k<ANTS;k++){
            vector<int> t(1,0);     // every ant starts at the hotel
            vector<bool> vis(N,false);
            vis[0]=true;
            while(t.size()<N){
                int cur=t.back();
                double p[N], sum=0;
                for(int j=0;j<N;j++){
                    p[j] = vis[j] ? 0 : pow(tau[cur][j],ALPHA)*pow(1.0/d[cur][j],BETA);
                    sum+=p[j];
                }
                double r=rnd()*sum;
                int nxt=0;
                for(int j=0;j<N;j++){
                    if(vis[j]) continue;
                    nxt=j;
                    r-=p[j];
                    if(r<=0) break;
                }
                t.push_back(nxt);
                vis[nxt]=true;
            }
            all.push_back(t);
            if(length(t)<bestL){ bestL=length(t); best=t; }
        }

        for(int i=0;i<N;i++) for(int j=0;j<N;j++) tau[i][j]*=(1-RHO);   // evaporation
        for(auto &t:all){
            double add=Q/length(t);                                     // deposition
            for(int i=0;i<N;i++){
                tau[t[i]][t[(i+1)%N]]+=add;
                tau[t[(i+1)%N]][t[i]]+=add;
            }
        }
        if(it%20==0) cout<<"Iteration "<<it<<" shortest = "<<bestL<<" km\n";
    }

    cout<<"\nOptimized tourist itinerary:\n";
    cout<<"  1. Hotel\n";
    for(int i=1;i<N;i++)
        cout<<"  "<<i+1<<". "<<place[best[i]]<<"  (+"<<d[best[i-1]][best[i]]<<" km)\n";
    cout<<"  back to Hotel (+"<<d[best[N-1]][0]<<" km)\n";
    cout<<"Total distance = "<<bestL<<" km\n";
    return 0;
}
