#include<bits/stdc++.h>
using namespace std;

const int F=20, NS=200, TRAIN=140;
double X[NS][F];
int Y[NS];
const int POP=30, GEN=60;

double rnd(){ return (double)rand()/RAND_MAX; }
double noise(){ return rnd()+rnd()+rnd()+rnd()-2; }   // roughly normal

// synthetic data: features 0-4 are useful, 5-6 are copies of 0-1 (redundant),
// features 7-19 are just noise
void makeData(){
    for(int i=0;i<NS;i++){
        Y[i]=i%2;
        for(int f=0;f<5;f++) X[i][f]=Y[i]*0.8+noise();
        X[i][5]=X[i][0]+0.1*noise();
        X[i][6]=X[i][1]+0.1*noise();
        for(int f=7;f<F;f++) X[i][f]=3*noise();
    }
}

// nearest centroid classifier using only selected features
double accuracy(vector<int> &mask){
    int k=0;
    for(int f=0;f<F;f++) k+=mask[f];
    if(k==0) return 0;
    double cen[2][F]={0};
    int cnt[2]={0};
    for(int i=0;i<TRAIN;i++){
        cnt[Y[i]]++;
        for(int f=0;f<F;f++) cen[Y[i]][f]+=X[i][f];
    }
    for(int c=0;c<2;c++)
        for(int f=0;f<F;f++) cen[c][f]/=cnt[c];

    int correct=0;
    for(int i=TRAIN;i<NS;i++){
        double d0=0, d1=0;
        for(int f=0;f<F;f++){
            if(!mask[f]) continue;
            d0+=(X[i][f]-cen[0][f])*(X[i][f]-cen[0][f]);
            d1+=(X[i][f]-cen[1][f])*(X[i][f]-cen[1][f]);
        }
        int pred = (d0<d1) ? 0 : 1;
        if(pred==Y[i]) correct++;
    }
    return (double)correct/(NS-TRAIN);
}

double fitness(vector<int> &m){
    int k=0;
    for(int f=0;f<F;f++) k+=m[f];
    return 0.9*accuracy(m) + 0.1*(1.0-(double)k/F);
}

vector<int> pick(vector<vector<int>> &pop){
    int a=rand()%POP, b=rand()%POP;
    return fitness(pop[a])>fitness(pop[b]) ? pop[a] : pop[b];
}

int main(){
    srand(5);
    makeData();
    srand(time(0));

    vector<vector<int>> pop(POP,vector<int>(F));
    for(auto &m:pop)
        for(int f=0;f<F;f++) m[f]=rand()%2;

    vector<int> best=pop[0];
    for(int g=0;g<GEN;g++){
        for(auto &m:pop) if(fitness(m)>fitness(best)) best=m;
        if(g%10==0) cout<<"Gen "<<g<<"  fitness = "<<fitness(best)<<"\n";
        vector<vector<int>> np;
        np.push_back(best);
        while(np.size()<POP){
            vector<int> a=pick(pop), b=pick(pop), ch(F);
            int cut=rand()%F;
            for(int f=0;f<F;f++) ch[f] = (f<cut) ? a[f] : b[f];   // single point crossover
            for(int f=0;f<F;f++) if(rnd()<0.05) ch[f]=1-ch[f];   // bit flip mutation
            np.push_back(ch);
        }
        pop=np;
    }

    vector<int> all(F,1);
    int k=0;
    cout<<"\nBest chromosome: ";
    for(int f=0;f<F;f++){ cout<<best[f]; k+=best[f]; }
    cout<<"\nSelected features: ";
    for(int f=0;f<F;f++) if(best[f]) cout<<"f"<<f+1<<" ";
    cout<<"\n\nAll 20 features      -> accuracy = "<<accuracy(all)*100<<"%\n";
    cout<<k<<" selected features  -> accuracy = "<<accuracy(best)*100<<"%\n";
    return 0;
}
