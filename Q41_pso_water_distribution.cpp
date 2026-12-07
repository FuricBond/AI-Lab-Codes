#include<bits/stdc++.h>
using namespace std;

// 2 pumping stations (S1, S2) supply 5 residential areas
const int NA=5;
string area[NA]={"Area1","Area2","Area3","Area4","Area5"};
double demand[NA]={150,200,120,180,100};          // m3 per hour
double pumpCap[2]={450,400};                      // m3 per hour
double pipeCap[2][NA]={{200,150,100,120,80},      // pipe S1 -> area
                       {100,180,150,200,120}};    // pipe S2 -> area
double eCoef[2][NA]={{0.30,0.45,0.60,0.55,0.70},  // kWh per m3 (height / distance)
                     {0.65,0.50,0.35,0.40,0.30}};
const double FRIC=0.0008;                          // pipe friction loss ~ flow^2

// particle: x[a] = part of area a's water that comes from S1 (rest from S2)
// so every area always gets exactly its demand
const int P=30, IT=200;
const double w=0.7, c1=1.5, c2=1.5;
double x[P][NA], v[P][NA], pb[P][NA], pbf[P];
double gb[NA], gbf=1e18;
double lo[NA], hi[NA];

double rnd(){ return (double)rand()/RAND_MAX; }

void flows(double f[],double q[2][NA]){
    for(int a=0;a<NA;a++){
        q[0][a]=f[a]*demand[a];
        q[1][a]=(1-f[a])*demand[a];
    }
}

double energy(double f[]){
    double q[2][NA], e=0;
    flows(f,q);
    for(int s=0;s<2;s++)
        for(int a=0;a<NA;a++) e+=eCoef[s][a]*q[s][a]+FRIC*q[s][a]*q[s][a];
    return e;
}

double fitness(double f[]){
    double q[2][NA], pen=0;
    flows(f,q);
    for(int s=0;s<2;s++){
        double out=0;
        for(int a=0;a<NA;a++) out+=q[s][a];
        if(out>pumpCap[s]) pen+=out-pumpCap[s];   // pump overloaded
    }
    return energy(f)+50*pen;
}

int main(){
    srand(time(0));
    cout<<fixed<<setprecision(1);

    // pipeline capacity gives the allowed range of each fraction
    for(int a=0;a<NA;a++){
        lo[a]=max(0.0,1-pipeCap[1][a]/demand[a]);
        hi[a]=min(1.0,pipeCap[0][a]/demand[a]);
    }

    for(int i=0;i<P;i++){
        for(int a=0;a<NA;a++){
            x[i][a]=lo[a]+rnd()*(hi[a]-lo[a]);
            v[i][a]=0;
            pb[i][a]=x[i][a];
        }
        pbf[i]=fitness(x[i]);
        if(pbf[i]<gbf){ gbf=pbf[i]; for(int a=0;a<NA;a++) gb[a]=x[i][a]; }
    }
    double before=gbf;

    for(int it=0;it<IT;it++){
        for(int i=0;i<P;i++){
            for(int a=0;a<NA;a++){
                v[i][a]=w*v[i][a]+c1*rnd()*(pb[i][a]-x[i][a])+c2*rnd()*(gb[a]-x[i][a]);
                x[i][a]+=v[i][a];
                x[i][a]=max(lo[a],min(hi[a],x[i][a]));
            }
            double f=fitness(x[i]);
            if(f<pbf[i]){ pbf[i]=f; for(int a=0;a<NA;a++) pb[i][a]=x[i][a]; }
            if(f<gbf){ gbf=f; for(int a=0;a<NA;a++) gb[a]=x[i][a]; }
        }
        if(it%40==0) cout<<"Iteration "<<it<<" fitness = "<<gbf<<"\n";
    }

    double q[2][NA];
    flows(gb,q);
    cout<<"\nOptimized water distribution (m3/hr):\n";
    cout<<"Area      Demand   From S1   From S2\n";
    for(int a=0;a<NA;a++)
        cout<<setw(8)<<left<<area[a]<<right<<setw(8)<<demand[a]<<setw(10)<<q[0][a]<<setw(10)<<q[1][a]<<"\n";
    for(int s=0;s<2;s++){
        double out=0;
        for(int a=0;a<NA;a++) out+=q[s][a];
        cout<<"Station S"<<s+1<<" pumps "<<out<<" of "<<pumpCap[s]<<" m3/hr\n";
    }
    cout<<"Pumping energy of best random plan = "<<before<<" kWh/hr\n";
    cout<<"Pumping energy after PSO           = "<<energy(gb)<<" kWh/hr\n";
    return 0;
}
