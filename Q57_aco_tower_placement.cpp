#include<bits/stdc++.h>
using namespace std;

const int T=12;            // possible tower sites
int tx[T]={5,20,35,5,20,35,5,20,35,12,28,28};
int ty[T]={5,5,5,20,20,20,35,35,35,28,12,28};
int rad[T]={10,12,10,12,15,12,10,12,10,8,8,9};
int cost[T]={12,15,12,14,20,14,12,15,12,8,8,9};     // lakhs
const int SIZE=40;
const double TARGET=95;    // ant stops after reaching this coverage %

double tau[T];
const int ANTS=10, IT=50;
const double ALPHA=1, BETA=2, RHO=0.3;
const double LAMBDA=0.2;   // weight of cost in fitness

double rnd(){ return (double)rand()/RAND_MAX; }

vector<pair<int,int>> pts;   // points of the city we want to cover

bool covers(int t,pair<int,int> p){
    int dx=tx[t]-p.first, dy=ty[t]-p.second;
    return dx*dx+dy*dy<=rad[t]*rad[t];
}

double coverage(vector<int> &sel){
    int c=0;
    for(auto &p:pts)
        for(int t:sel) if(covers(t,p)){ c++; break; }
    return 100.0*c/pts.size();
}

int totalCost(vector<int> &sel){
    int s=0;
    for(int t:sel) s+=cost[t];
    return s;
}

double fitness(vector<int> &sel){ return coverage(sel)-LAMBDA*totalCost(sel); }

vector<int> antBuild(){
    vector<int> sel;
    vector<bool> used(T,false);
    while(coverage(sel)<TARGET){
        double cur=coverage(sel);
        double p[T], sum=0;
        for(int t=0;t<T;t++){
            p[t]=0;
            if(used[t]) continue;
            sel.push_back(t);
            double gain=coverage(sel)-cur;      // extra area this tower gives
            sel.pop_back();
            if(gain<=0) continue;
            p[t]=pow(tau[t],ALPHA)*pow(gain/cost[t],BETA);
            sum+=p[t];
        }
        if(sum==0) break;
        double r=rnd()*sum;
        int pick=-1;
        for(int t=0;t<T;t++){
            if(p[t]==0) continue;
            pick=t; r-=p[t];
            if(r<=0) break;
        }
        sel.push_back(pick);
        used[pick]=true;
    }
    return sel;
}

int main(){
    srand(time(0));
    for(int x=0;x<=SIZE;x+=2)
        for(int y=0;y<=SIZE;y+=2) pts.push_back({x,y});
    for(int t=0;t<T;t++) tau[t]=1;

    vector<int> best;
    double bestF=-1e9;
    for(int it=0;it<IT;it++){
        vector<vector<int>> sols;
        for(int a=0;a<ANTS;a++){
            sols.push_back(antBuild());
            double f=fitness(sols.back());
            if(f>bestF){ bestF=f; best=sols.back(); }
        }
        for(int t=0;t<T;t++) tau[t]*=(1-RHO);
        for(auto &s:sols){
            double add=max(0.0,fitness(s))/100;
            for(int t:s) tau[t]+=add;
        }
        if(it%10==0) cout<<"Iteration "<<it<<" : towers "<<best.size()<<", coverage "<<coverage(best)
                         <<"%, cost "<<totalCost(best)<<" lakhs\n";
    }

    sort(best.begin(),best.end());
    cout<<"\nSelected tower locations:\n";
    for(int t:best)
        cout<<"  Tower T"<<t+1<<" at ("<<tx[t]<<","<<ty[t]<<") range "<<rad[t]<<" km, cost "<<cost[t]<<" lakhs\n";
    cout<<"Coverage = "<<coverage(best)<<" %\n";
    cout<<"Total installation cost = "<<totalCost(best)<<" lakhs\n";

    cout<<"\nCity map (T = tower, + = covered, . = no signal):\n";
    for(int y=SIZE;y>=0;y-=2){
        for(int x=0;x<=SIZE;x+=2){
            char ch='.';
            for(int t:best){
                if(abs(tx[t]-x)<=1 && abs(ty[t]-y)<=1){ ch='T'; break; }
                if(covers(t,{x,y})) ch='+';
            }
            cout<<ch;
        }
        cout<<"\n";
    }
    return 0;
}
