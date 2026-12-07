#include<bits/stdc++.h>
using namespace std;

const int VM=10, TK=20;
int vcpu[VM]={8,8,4,4,16,8,4,8,16,4};
int vmem[VM]={16,32,8,16,32,16,8,16,64,8};
int tcpu[TK]={2,1,4,2,3,1,2,6,1,2,3,4,2,1,5,2,3,1,2,4};
int tmem[TK]={4,6,4,8,2,2,6,8,4,2,10,4,4,6,8,2,6,4,4,6};

const int P=40, IT=300;
const double w=0.6, c1=1.6, c2=1.6;
double x[P][TK], v[P][TK], pb[P][TK], pbf[P];
double gb[TK], gbf=1e18;

double rnd(){ return (double)rand()/RAND_MAX; }

// position value 0..9.99 -> VM number (integer part)
int vmOf(double val){ return min(VM-1,max(0,(int)val)); }

void util(double pos[],double cu[],double mu[]){
    int uc[VM]={0}, um[VM]={0};
    for(int t=0;t<TK;t++){ int k=vmOf(pos[t]); uc[k]+=tcpu[t]; um[k]+=tmem[t]; }
    for(int k=0;k<VM;k++){ cu[k]=100.0*uc[k]/vcpu[k]; mu[k]=100.0*um[k]/vmem[k]; }
}

double fitness(double pos[]){
    double cu[VM], mu[VM];
    util(pos,cu,mu);
    double mc=0, mm=0;
    for(int k=0;k<VM;k++){ mc+=cu[k]; mm+=mu[k]; }
    mc/=VM; mm/=VM;
    double imb=0, waste=0, over=0;
    for(int k=0;k<VM;k++){
        imb+=fabs(cu[k]-mc)+fabs(mu[k]-mm);    // load imbalance
        waste+=fabs(cu[k]-mu[k]);              // unused resource
        if(cu[k]>100) over+=cu[k]-100;         // capacity constraint
        if(mu[k]>100) over+=mu[k]-100;
    }
    return imb/VM + 0.2*waste/VM + 50*over;
}

void show(double pos[]){
    double cu[VM], mu[VM];
    util(pos,cu,mu);
    for(int k=0;k<VM;k++){
        cout<<"  VM"<<k+1<<"\tCPU "<<setw(6)<<cu[k]<<"%\tMEM "<<setw(6)<<mu[k]<<"%\t";
        for(int t=0;t<TK;t++) if(vmOf(pos[t])==k) cout<<"T"<<t+1<<" ";
        cout<<"\n";
    }
    cout<<"  fitness (lower is better) = "<<fitness(pos)<<"\n";
}

int main(){
    srand(time(0));
    cout<<fixed<<setprecision(1);

    for(int i=0;i<P;i++){
        for(int t=0;t<TK;t++){
            x[i][t]=rnd()*VM;
            v[i][t]=(rnd()-0.5)*2;
            pb[i][t]=x[i][t];
        }
        pbf[i]=fitness(x[i]);
        if(pbf[i]<gbf){ gbf=pbf[i]; for(int t=0;t<TK;t++) gb[t]=x[i][t]; }
    }
    double before[TK];
    for(int t=0;t<TK;t++) before[t]=x[0][t];

    for(int it=0;it<IT;it++){
        for(int i=0;i<P;i++){
            for(int t=0;t<TK;t++){
                v[i][t]=w*v[i][t]+c1*rnd()*(pb[i][t]-x[i][t])+c2*rnd()*(gb[t]-x[i][t]);
                v[i][t]=max(-3.0,min(3.0,v[i][t]));
                x[i][t]+=v[i][t];
                if(x[i][t]<0) x[i][t]=0;
                if(x[i][t]>VM-0.01) x[i][t]=VM-0.01;
            }
            // small random jump sometimes, helps with the integer VM numbers
            if(rnd()<0.1) x[i][rand()%TK]=rnd()*VM;
            double f=fitness(x[i]);
            if(f<pbf[i]){ pbf[i]=f; for(int t=0;t<TK;t++) pb[i][t]=x[i][t]; }
            if(f<gbf){ gbf=f; for(int t=0;t<TK;t++) gb[t]=x[i][t]; }
        }
        if(it%50==0) cout<<"Iteration "<<it<<" best fitness = "<<gbf<<"\n";
    }

    cout<<"\nBEFORE (random allocation):\n";
    show(before);
    cout<<"\nAFTER PSO:\n";
    show(gb);
    return 0;
}
