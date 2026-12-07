#include<bits/stdc++.h>
using namespace std;

const int P=5, M=3, K=3;   // products, machines, operations per product
// each product goes through 3 machines in its own order
int mach[P][K]={{0,1,2},{1,0,2},{2,1,0},{0,2,1},{1,2,0}};
int tim[P][K] ={{3,2,2},{2,4,1},{3,3,2},{2,3,2},{3,2,3}};
int availFrom[M]={0,2,1};  // machine is under maintenance until this time

const int POP=40, GEN=150;
const int L=P*K;

double rnd(){ return (double)rand()/RAND_MAX; }

struct Entry{ int p,k,m,s,e; };

// chromosome = list of product numbers, each appears K times.
// the i-th time product p appears means its i-th operation
int makespan(vector<int> &ch, vector<Entry> *plan=NULL){
    int nextOp[P]={0}, prodFree[P]={0}, mFree[M];
    for(int m=0;m<M;m++) mFree[m]=availFrom[m];
    int ms=0;
    for(int p:ch){
        int k=nextOp[p]++;
        int m=mach[p][k];
        int s=max(prodFree[p],mFree[m]);
        int e=s+tim[p][k];
        prodFree[p]=e;
        mFree[m]=e;
        ms=max(ms,e);
        if(plan) plan->push_back({p,k,m,s,e});
    }
    return ms;
}

vector<int> pick(vector<vector<int>> &pop){
    int a=rand()%POP, b=rand()%POP;
    return makespan(pop[a])<makespan(pop[b]) ? pop[a] : pop[b];
}

// job based crossover: some products keep their positions from parent a,
// the remaining positions are filled with the other products in parent b's order
vector<int> crossover(vector<int> &a,vector<int> &b){
    bool keep[P];
    for(int p=0;p<P;p++) keep[p]=rand()%2;
    vector<int> c(L,-1);
    for(int i=0;i<L;i++) if(keep[a[i]]) c[i]=a[i];
    int j=0;
    for(int i=0;i<L;i++){
        if(c[i]!=-1) continue;
        while(keep[b[j]]) j++;
        c[i]=b[j++];
    }
    return c;
}

void mutate(vector<int> &c){
    if(rnd()<0.3) swap(c[rand()%L],c[rand()%L]);
}

int main(){
    srand(time(0));
    vector<int> base;
    for(int p=0;p<P;p++)
        for(int k=0;k<K;k++) base.push_back(p);

    vector<vector<int>> pop(POP,base);
    for(auto &c:pop) random_shuffle(c.begin(),c.end());

    vector<int> best=pop[0];
    for(auto &c:pop) if(makespan(c)<makespan(best)) best=c;
    int initial=makespan(best);

    for(int g=0;g<GEN;g++){
        vector<vector<int>> np;
        np.push_back(best);
        while(np.size()<POP){
            vector<int> a=pick(pop), b=pick(pop);
            vector<int> ch=crossover(a,b);
            mutate(ch);
            np.push_back(ch);
        }
        pop=np;
        for(auto &c:pop) if(makespan(c)<makespan(best)) best=c;
        if(g%30==0) cout<<"Generation "<<g<<" best makespan = "<<makespan(best)<<"\n";
    }

    vector<Entry> plan;
    int ms=makespan(best,&plan);
    cout<<"\nBest chromosome: ";
    for(int p:best) cout<<p+1<<" ";
    cout<<"\n\nProduct  Op  Machine  Start  End\n";
    for(auto &e:plan)
        cout<<"  P"<<e.p+1<<"     "<<e.k+1<<"    M"<<e.m+1<<"      "<<setw(2)<<e.s<<"    "<<setw(2)<<e.e<<"\n";

    cout<<"\nGantt chart (x = machine not available):\n";
    for(int m=0;m<M;m++){
        cout<<"M"<<m+1<<" |";
        for(int t=0;t<ms;t++){
            char c= (t<availFrom[m]) ? 'x' : '.';
            for(auto &e:plan)
                if(e.m==m && e.s<=t && t<e.e) c='1'+e.p;
            cout<<c;
        }
        cout<<"|\n";
    }
    cout<<"\nMakespan of best random schedule = "<<initial<<"\n";
    cout<<"Makespan after GA                = "<<ms<<"\n";
    return 0;
}
