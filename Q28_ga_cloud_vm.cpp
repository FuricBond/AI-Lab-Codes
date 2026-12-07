#include<bits/stdc++.h>
using namespace std;

const int VM=10, TK=20;
int vcpu[VM]={8,8,4,4,16,8,4,8,16,4};          // cores
int vmem[VM]={16,32,8,16,32,16,8,16,64,8};     // GB
int tcpu[TK]={2,1,4,2,3,1,2,6,1,2,3,4,2,1,5,2,3,1,2,4};
int tmem[TK]={4,6,4,8,2,2,6,8,4,2,10,4,4,6,8,2,6,4,4,6};

const int POP=50, GEN=300;

double rnd(){ return (double)rand()/RAND_MAX; }

void usage(vector<int> &c,double cu[],double mu[]){
    int uc[VM]={0}, um[VM]={0};
    for(int t=0;t<TK;t++){ uc[c[t]]+=tcpu[t]; um[c[t]]+=tmem[t]; }
    for(int v=0;v<VM;v++){
        cu[v]=100.0*uc[v]/vcpu[v];
        mu[v]=100.0*um[v]/vmem[v];
    }
}

double sd(double a[]){
    double m=0, s=0;
    for(int i=0;i<VM;i++) m+=a[i];
    m/=VM;
    for(int i=0;i<VM;i++) s+=(a[i]-m)*(a[i]-m);
    return sqrt(s/VM);
}

// lower is better
double cost(vector<int> &c){
    double cu[VM], mu[VM];
    usage(c,cu,mu);
    double over=0, waste=0;
    for(int v=0;v<VM;v++){
        if(cu[v]>100) over+=cu[v]-100;
        if(mu[v]>100) over+=mu[v]-100;
        waste+=fabs(cu[v]-mu[v]);   // cpu full but memory idle (or opposite) = wastage
    }
    return sd(cu)+sd(mu)+0.2*waste/VM+50*over;
}

void report(vector<int> &c){
    double cu[VM], mu[VM];
    usage(c,cu,mu);
    cout<<"VM   CPU%    MEM%   tasks\n";
    for(int v=0;v<VM;v++){
        cout<<"VM"<<v+1<<(v<9?" ":"")<<" "<<setw(6)<<cu[v]<<"  "<<setw(6)<<mu[v]<<"   ";
        for(int t=0;t<TK;t++) if(c[t]==v) cout<<"T"<<t+1<<" ";
        cout<<"\n";
    }
    cout<<"CPU std dev = "<<sd(cu)<<", MEM std dev = "<<sd(mu)<<", cost = "<<cost(c)<<"\n";
}

vector<int> tour(vector<vector<int>> &pop){
    int a=rand()%POP, b=rand()%POP;
    return cost(pop[a])<cost(pop[b]) ? pop[a] : pop[b];
}

int main(){
    srand(time(0));
    cout<<fixed<<setprecision(1);

    // chromosome: c[t] = VM given to task t
    vector<vector<int>> pop(POP,vector<int>(TK));
    for(auto &c:pop)
        for(int t=0;t<TK;t++) c[t]=rand()%VM;

    vector<int> before=pop[0];
    vector<int> best=pop[0];

    for(int g=0;g<GEN;g++){
        for(auto &c:pop) if(cost(c)<cost(best)) best=c;
        vector<vector<int>> np;
        np.push_back(best);
        while(np.size()<POP){
            vector<int> a=tour(pop), b=tour(pop), ch(TK);
            for(int t=0;t<TK;t++) ch[t] = (rand()%2) ? a[t] : b[t];   // uniform crossover
            for(int t=0;t<TK;t++) if(rnd()<0.05) ch[t]=rand()%VM;      // mutation
            np.push_back(ch);
        }
        pop=np;
        if(g%50==0) cout<<"Generation "<<g<<" cost = "<<cost(best)<<"\n";
    }

    cout<<"\n--- BEFORE (random allocation) ---\n";
    report(before);
    cout<<"\n--- AFTER GA optimization ---\n";
    report(best);
    return 0;
}
