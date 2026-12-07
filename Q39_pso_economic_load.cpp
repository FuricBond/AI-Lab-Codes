#include<bits/stdc++.h>
using namespace std;

// economic load dispatch with PSO
const int G=5;
double a[G]={0.0070,0.0095,0.0090,0.0090,0.0080};
double b[G]={7.0,10.0,8.5,11.0,10.5};
double c[G]={240,200,220,200,220};
double pmin[G]={50,40,40,30,30};
double pmax[G]={200,150,180,120,150};
const double DEMAND=500;

const int P=30, IT=200;
const double w=0.7, c1=1.5, c2=1.5;
double x[P][G], v[P][G], pb[P][G], pbf[P];
double gb[G], gbf=1e18;

double rnd(){ return (double)rand()/RAND_MAX; }

double cost(double p[]){
    double s=0;
    for(int i=0;i<G;i++) s+=a[i]*p[i]*p[i]+b[i]*p[i]+c[i];
    return s;
}

// move all outputs up/down equally until total = demand (limits are kept)
void repair(double p[]){
    for(int it=0;it<100;it++){
        double sum=0;
        for(int i=0;i<G;i++) sum+=p[i];
        double diff=DEMAND-sum;
        if(fabs(diff)<1e-4) break;
        for(int i=0;i<G;i++) p[i]=max(pmin[i],min(pmax[i],p[i]+diff/G));
    }
}

// fitness = cost + big penalty when total power is not equal to demand
double fitness(double p[]){
    double sum=0;
    for(int i=0;i<G;i++) sum+=p[i];
    return cost(p)+100*fabs(sum-DEMAND);
}

int main(){
    srand(time(0));
    cout<<fixed<<setprecision(2);

    for(int i=0;i<P;i++){
        for(int d=0;d<G;d++){
            x[i][d]=pmin[d]+rnd()*(pmax[d]-pmin[d]);
            v[i][d]=0;
        }
        repair(x[i]);
        for(int d=0;d<G;d++) pb[i][d]=x[i][d];
        pbf[i]=fitness(x[i]);
        if(pbf[i]<gbf){ gbf=pbf[i]; for(int d=0;d<G;d++) gb[d]=x[i][d]; }
    }

    for(int it=0;it<IT;it++){
        for(int i=0;i<P;i++){
            for(int d=0;d<G;d++){
                v[i][d]=w*v[i][d]+c1*rnd()*(pb[i][d]-x[i][d])+c2*rnd()*(gb[d]-x[i][d]);
                x[i][d]+=v[i][d];
                x[i][d]=max(pmin[d],min(pmax[d],x[i][d]));   // capacity limits
            }
            repair(x[i]);   // total must match the demand
            double f=fitness(x[i]);
            if(f<pbf[i]){ pbf[i]=f; for(int d=0;d<G;d++) pb[i][d]=x[i][d]; }
            if(f<gbf){ gbf=f; for(int d=0;d<G;d++) gb[d]=x[i][d]; }
        }
        if(it%40==0) cout<<"Iteration "<<it<<" best fitness = "<<gbf<<"\n";
    }

    cout<<"\nOptimal power distribution (demand "<<DEMAND<<" MW):\n";
    double sum=0;
    for(int d=0;d<G;d++){
        cout<<"  G"<<d+1<<" = "<<setw(7)<<gb[d]<<" MW   (limits "<<pmin[d]<<" - "<<pmax[d]<<")\n";
        sum+=gb[d];
    }
    cout<<"Total power      = "<<sum<<" MW\n";
    cout<<"Generation cost  = Rs "<<cost(gb)<<" per hour\n";
    return 0;
}
