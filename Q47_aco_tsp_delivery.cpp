#include<bits/stdc++.h>
using namespace std;

const int N=11;   // node 0 = warehouse, 1..10 = customers
int px[N]={50,20,80,10,90,40,70,30,60,15,85};
int py[N]={50,30,20,70,60,90,85,10,40,50,40};
double d[N][N], tau[N][N];

const int ANTS=15, IT=100;
const double ALPHA=1, BETA=3, RHO=0.5, Q=100;

double rnd(){ return (double)rand()/RAND_MAX; }

double tourLen(vector<int> &t){
    double s=0;
    for(int i=0;i+1<t.size();i++) s+=d[t[i]][t[i+1]];
    return s+d[t.back()][t[0]];
}

vector<int> buildTour(){
    vector<int> tour;
    vector<bool> vis(N,false);
    int cur=0;
    tour.push_back(0);
    vis[0]=true;
    for(int step=1;step<N;step++){
        // probability ~ tau^alpha * (1/distance)^beta
        double p[N], sum=0;
        for(int j=0;j<N;j++){
            p[j]=0;
            if(!vis[j]){
                p[j]=pow(tau[cur][j],ALPHA)*pow(1.0/d[cur][j],BETA);
                sum+=p[j];
            }
        }
        double r=rnd()*sum;
        int nxt=-1;
        for(int j=0;j<N;j++){
            if(vis[j]) continue;
            nxt=j;
            r-=p[j];
            if(r<=0) break;
        }
        tour.push_back(nxt);
        vis[nxt]=true;
        cur=nxt;
    }
    return tour;
}

int main(){
    srand(time(0));
    for(int i=0;i<N;i++)
        for(int j=0;j<N;j++){
            d[i][j]=sqrt((px[i]-px[j])*(px[i]-px[j])+(py[i]-py[j])*(py[i]-py[j]));
            tau[i][j]=1.0;   // initial pheromone
        }

    vector<int> best;
    double bestLen=1e18;
    vector<double> avgHist, bestHist;

    for(int it=0;it<IT;it++){
        vector<vector<int>> tours;
        double avg=0;
        for(int k=0;k<ANTS;k++){
            tours.push_back(buildTour());
            double L=tourLen(tours.back());
            avg+=L/ANTS;
            if(L<bestLen){ bestLen=L; best=tours.back(); }
        }
        // evaporation
        for(int i=0;i<N;i++)
            for(int j=0;j<N;j++) tau[i][j]*=(1-RHO);
        // deposition: shorter tour -> more pheromone
        for(auto &t:tours){
            double L=tourLen(t);
            for(int i=0;i<N;i++){
                int a=t[i], b=t[(i+1)%N];
                tau[a][b]+=Q/L;
                tau[b][a]+=Q/L;
            }
        }
        avgHist.push_back(avg);
        bestHist.push_back(bestLen);
    }

    cout<<fixed<<setprecision(2);
    cout<<"Shortest delivery route:\nWarehouse";
    for(int i=1;i<N;i++) cout<<" -> C"<<best[i];
    cout<<" -> Warehouse\n";
    cout<<"Minimum total distance = "<<bestLen<<"\n";

    // bar = average tour of the colony in that iteration (it drops as ants agree on a route)
    cout<<"\nRoute distance over iterations (bar = average of all ants):\n";
    for(int it=0;it<IT;it+=10)
        cout<<"Iter "<<setw(3)<<it<<" | "<<string((int)(avgHist[it]/avgHist[0]*50),'#')
            <<" avg "<<avgHist[it]<<", best "<<bestHist[it]<<"\n";
    cout<<"Iter "<<setw(3)<<IT-1<<" | "<<string((int)(avgHist[IT-1]/avgHist[0]*50),'#')
        <<" avg "<<avgHist[IT-1]<<", best "<<bestHist[IT-1]<<"\n";
    return 0;
}
