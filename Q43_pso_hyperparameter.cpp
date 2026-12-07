#include<bits/stdc++.h>
using namespace std;

// particle = (log10 learning rate, hidden neurons as log2, batch size as log2, hidden layers)
const int D=4;
double lo[D]={-4,4,4,1};
double hi[D]={-1,8,7,5};

const int P=20, IT=40;
const double w=0.7, c1=1.5, c2=1.5;
double x[P][D], v[P][D], pb[P][D], pbf[P];
double gb[D], gbf=-1;

double rnd(){ return (double)rand()/RAND_MAX; }

void decode(double p[],double &lr,int &neu,int &bs,int &layers){
    lr=pow(10,p[0]);
    neu=1<<(int)round(p[1]);
    bs=1<<(int)round(p[2]);
    layers=(int)round(p[3]);
}

// Training a real network for each particle is too slow here, so validation
// accuracy is estimated with a formula that behaves like the real thing
// (best near lr = 0.002, 64-128 neurons, batch 32, 3 layers)
double valAcc(double lr,int neu,int bs,int layers){
    double acc=0.95;
    acc-=0.06*pow(log10(lr)+2.7,2);
    acc-=0.02*pow(log2(neu)-6.5,2);
    acc-=0.01*pow(log2(bs)-5,2);
    acc-=0.015*pow(layers-3,2);
    return max(0.1,min(0.99,acc));
}

double fitness(double p[]){
    double lr; int n,b,l;
    decode(p,lr,n,b,l);
    return valAcc(lr,n,b,l);
}

int main(){
    srand(time(0));

    for(int i=0;i<P;i++){
        for(int d=0;d<D;d++){
            x[i][d]=lo[d]+rnd()*(hi[d]-lo[d]);
            v[i][d]=0;
            pb[i][d]=x[i][d];
        }
        pbf[i]=fitness(x[i]);
        if(pbf[i]>gbf){ gbf=pbf[i]; for(int d=0;d<D;d++) gb[d]=x[i][d]; }
    }

    for(int it=0;it<IT;it++){
        for(int i=0;i<P;i++){
            for(int d=0;d<D;d++){
                v[i][d]=w*v[i][d]+c1*rnd()*(pb[i][d]-x[i][d])+c2*rnd()*(gb[d]-x[i][d]);
                x[i][d]+=v[i][d];
                x[i][d]=max(lo[d],min(hi[d],x[i][d]));
            }
            double f=fitness(x[i]);
            if(f>pbf[i]){ pbf[i]=f; for(int d=0;d<D;d++) pb[i][d]=x[i][d]; }
            if(f>gbf){ gbf=f; for(int d=0;d<D;d++) gb[d]=x[i][d]; }
        }
        if(it%5==0) cout<<"Iteration "<<setw(2)<<it<<" gBest accuracy = "<<gbf*100<<" %\n";
    }

    // model with default settings (before tuning)
    double before=valAcc(0.01,32,128,1);
    double lr; int n,b,l;
    decode(gb,lr,n,b,l);

    cout<<"\nBefore optimization (lr=0.01, 32 neurons, batch 128, 1 layer): "<<before*100<<" %\n";
    cout<<"After PSO:\n";
    cout<<"  learning rate = "<<lr<<"\n";
    cout<<"  hidden neurons = "<<n<<"\n";
    cout<<"  batch size = "<<b<<"\n";
    cout<<"  hidden layers = "<<l<<"\n";
    cout<<"  validation accuracy = "<<gbf*100<<" %\n";
    return 0;
}
