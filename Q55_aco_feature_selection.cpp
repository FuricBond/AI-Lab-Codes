#include<bits/stdc++.h>
using namespace std;

const int F=20, NS=200, TRAIN=140;
double X[NS][F];
int Y[NS];
double tau[F], eta[F];

const int ANTS=15, IT=40;
const double ALPHA=1, BETA=1, RHO=0.2;

double rnd(){ return (double)rand()/RAND_MAX; }
double noise(){ return rnd()+rnd()+rnd()+rnd()-2; }

void makeData(){
    for(int i=0;i<NS;i++){
        Y[i]=i%2;
        for(int f=0;f<5;f++) X[i][f]=Y[i]*0.8+noise();   // useful
        X[i][5]=X[i][0]+0.1*noise();                      // redundant copies
        X[i][6]=X[i][1]+0.1*noise();
        for(int f=7;f<F;f++) X[i][f]=3*noise();           // irrelevant
    }
}

double accuracy(vector<int> &m){
    double cen[2][F]={0};
    int cnt[2]={0};
    for(int i=0;i<TRAIN;i++){
        cnt[Y[i]]++;
        for(int f=0;f<F;f++) cen[Y[i]][f]+=X[i][f];
    }
    for(int c=0;c<2;c++) for(int f=0;f<F;f++) cen[c][f]/=cnt[c];
    int ok=0;
    for(int i=TRAIN;i<NS;i++){
        double d0=0, d1=0;
        for(int f=0;f<F;f++) if(m[f]){
            d0+=pow(X[i][f]-cen[0][f],2);
            d1+=pow(X[i][f]-cen[1][f],2);
        }
        if((d0<d1 ? 0 : 1)==Y[i]) ok++;
    }
    return (double)ok/(NS-TRAIN);
}

double fitness(vector<int> &m){
    int k=0;
    for(int f=0;f<F;f++) k+=m[f];
    if(k==0) return 0;
    return 0.9*accuracy(m)+0.1*(1-(double)k/F);
}

// heuristic = how well a single feature separates the 2 classes (Fisher score)
void computeEta(){
    for(int f=0;f<F;f++){
        double m[2]={0}, s[2]={0};
        int c[2]={0};
        for(int i=0;i<TRAIN;i++){ m[Y[i]]+=X[i][f]; c[Y[i]]++; }
        m[0]/=c[0]; m[1]/=c[1];
        for(int i=0;i<TRAIN;i++) s[Y[i]]+=pow(X[i][f]-m[Y[i]],2);
        s[0]/=c[0]; s[1]/=c[1];
        eta[f]=(m[1]-m[0])*(m[1]-m[0])/(s[0]+s[1])+0.01;
    }
}

// ant picks k features one by one (features = nodes it visits)
vector<int> antSubset(){
    vector<int> mask(F,0);
    int k=3+rand()%8;
    for(int step=0;step<k;step++){
        double p[F], sum=0;
        for(int f=0;f<F;f++){
            p[f] = mask[f] ? 0 : pow(tau[f],ALPHA)*pow(eta[f],BETA);
            sum+=p[f];
        }
        double r=rnd()*sum;
        int pick=-1;
        for(int f=0;f<F;f++){
            if(mask[f]) continue;
            pick=f; r-=p[f];
            if(r<=0) break;
        }
        mask[pick]=1;
    }
    return mask;
}

int main(){
    srand(5);
    makeData();
    srand(time(0));
    computeEta();
    for(int f=0;f<F;f++) tau[f]=1;

    vector<int> best;
    double bestF=-1;
    for(int it=0;it<IT;it++){
        vector<vector<int>> subs;
        for(int a=0;a<ANTS;a++){
            subs.push_back(antSubset());
            double fit=fitness(subs.back());
            if(fit>bestF){ bestF=fit; best=subs.back(); }
        }
        for(int f=0;f<F;f++) tau[f]*=(1-RHO);
        for(auto &m:subs){
            double fit=fitness(m);
            for(int f=0;f<F;f++) if(m[f]) tau[f]+=fit;   // better subset -> more pheromone
        }
        if(it%10==0) cout<<"Iteration "<<it<<" best fitness = "<<bestF<<"\n";
    }

    vector<int> all(F,1);
    int k=0;
    cout<<"\nBest feature subset: ";
    for(int f=0;f<F;f++) if(best[f]){ cout<<"f"<<f+1<<" "; k++; }
    double mx=*max_element(tau,tau+F);
    cout<<"\nPheromone on each feature:\n";
    for(int f=0;f<F;f++) cout<<"  f"<<f+1<<(f<9?" ":"")<<" "<<string((int)(tau[f]/mx*40),'|')<<"\n";
    cout<<"\nAll 20 features      -> accuracy "<<accuracy(all)*100<<" %\n";
    cout<<k<<" selected features  -> accuracy "<<accuracy(best)*100<<" %\n";
    return 0;
}
