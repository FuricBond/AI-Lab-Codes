#include<bits/stdc++.h>
using namespace std;

const int J=10, M=5;
// each job = 2 operations (machine, time) done in this order
int opM[J][2]={{0,2},{1,3},{0,4},{2,1},{3,0},{4,2},{1,4},{3,1},{4,0},{2,3}};
int opT[J][2]={{4,3},{3,2},{2,4},{5,2},{3,3},{2,4},{4,3},{2,3},{3,2},{3,4}};
vector<int> pre[J];   // job dependencies (must finish before this job starts)

double tau[J+1][J];   // tau[last job][next job], row J = start
double eta[J];

const int ANTS=30, IT=150;
const double ALPHA=0.5, BETA=1, RHO=0.2, Q=10;

double rnd(){ return (double)rand()/RAND_MAX; }

int makespan(vector<int> &seq, bool print=false){
    int mFree[M]={0}, done[J]={0};
    int ms=0;
    for(int j:seq){
        int t=0;
        for(int p:pre[j]) t=max(t,done[p]);
        for(int k=0;k<2;k++){
            int m=opM[j][k];
            int s=max(t,mFree[m]);
            int e=s+opT[j][k];
            if(print) cout<<"  J"<<j+1<<" op"<<k+1<<" on M"<<m+1<<" : "<<setw(2)<<s<<" -> "<<setw(2)<<e<<"\n";
            mFree[m]=e;
            t=e;
        }
        done[j]=t;
        ms=max(ms,t);
    }
    return ms;
}

vector<int> buildSequence(){
    vector<int> seq;
    vector<bool> used(J,false);
    int last=J;
    while(seq.size()<J){
        vector<int> cand;
        vector<double> p;
        double sum=0;
        for(int j=0;j<J;j++){
            if(used[j]) continue;
            bool ready=true;
            for(int q:pre[j]) if(!used[q]) ready=false;
            if(!ready) continue;
            cand.push_back(j);
            p.push_back(pow(tau[last][j],ALPHA)*pow(eta[j],BETA));
            sum+=p.back();
        }
        double r=rnd()*sum;
        int k=0;
        while(k<cand.size()-1 && r>p[k]){ r-=p[k]; k++; }
        int j=cand[k];
        seq.push_back(j);
        used[j]=true;
        last=j;
    }
    return seq;
}

int main(){
    srand(time(0));
    pre[2]={0};   // J3 after J1
    pre[5]={1};   // J6 after J2
    pre[8]={4};   // J9 after J5

    for(int j=0;j<J;j++) eta[j]=1.0/(opT[j][0]+opT[j][1]);   // shorter job = more attractive
    for(int i=0;i<=J;i++) for(int j=0;j<J;j++) tau[i][j]=1.0;

    vector<int> best;
    int bestMs=INT_MAX;
    for(int it=0;it<IT;it++){
        vector<vector<int>> seqs;
        for(int k=0;k<ANTS;k++){
            seqs.push_back(buildSequence());
            int ms=makespan(seqs.back());
            if(ms<bestMs){ bestMs=ms; best=seqs.back(); }
        }
        for(int i=0;i<=J;i++) for(int j=0;j<J;j++) tau[i][j]*=(1-RHO);
        for(auto &s:seqs){
            double add=Q/makespan(s);
            int last=J;
            for(int j:s){ tau[last][j]+=add; last=j; }
        }
        if(it%20==0) cout<<"Iteration "<<it<<" best makespan = "<<bestMs<<"\n";
    }

    cout<<"\nOptimized job sequence: ";
    for(int j:best) cout<<"J"<<j+1<<" ";
    cout<<"\n\nSchedule:\n";
    makespan(best,true);
    cout<<"\nMinimum production time (makespan) = "<<bestMs<<"\n";
    return 0;
}
