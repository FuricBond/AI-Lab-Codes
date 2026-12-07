#include<bits/stdc++.h>
using namespace std;

const int NP=4, NM=3;
string prod[NP]={"Bolts","Gears","Shafts","Panels"};
int demand[NP]={100,80,120,60};                      // units to make
double capMin[NM]={600,500,700};                     // machine time available (min)
double ptime[NP][NM]={{2,3,2.5},{4,3,5},{3,4,2},{5,6,4}};   // minutes per unit
double pcost[NP][NM]={{5,4,6},{9,10,7},{6,5,8},{12,10,13}}; // Rs per unit

const int D=NP*NM;
const int P=30, IT=200;
const double w=0.7, c1=1.5, c2=1.5;
double x[P][D], v[P][D], pb[P][D], pbf[P];
double gb[D], gbf=1e18;

double rnd(){ return (double)rand()/RAND_MAX; }

// particle holds a weight for each (product, machine).
// units of product p on machine m = demand[p] * weight / (sum of weights of p)
void allocation(double pos[],double u[NP][NM]){
    for(int p=0;p<NP;p++){
        double s=0;
        for(int m=0;m<NM;m++) s+=pos[p*NM+m];
        for(int m=0;m<NM;m++) u[p][m] = (s>0) ? demand[p]*pos[p*NM+m]/s : demand[p]/(double)NM;
    }
}

double fitness(double pos[]){
    double u[NP][NM];
    allocation(pos,u);
    double cost=0, load[NM]={0};
    for(int p=0;p<NP;p++)
        for(int m=0;m<NM;m++){
            cost+=u[p][m]*pcost[p][m];
            load[m]+=u[p][m]*ptime[p][m];
        }
    double finish=0, over=0;
    for(int m=0;m<NM;m++){
        finish=max(finish,load[m]);                 // completion time
        if(load[m]>capMin[m]) over+=load[m]-capMin[m];
    }
    return cost + 2*finish + 100*over;
}

int main(){
    srand(time(0));
    cout<<fixed<<setprecision(1);

    for(int i=0;i<P;i++){
        for(int d=0;d<D;d++){
            x[i][d]=rnd();
            v[i][d]=(rnd()-0.5)*0.2;
            pb[i][d]=x[i][d];
        }
        pbf[i]=fitness(x[i]);
        if(pbf[i]<gbf){ gbf=pbf[i]; for(int d=0;d<D;d++) gb[d]=x[i][d]; }
    }

    for(int it=0;it<IT;it++){
        for(int i=0;i<P;i++){
            for(int d=0;d<D;d++){
                v[i][d]=w*v[i][d]+c1*rnd()*(pb[i][d]-x[i][d])+c2*rnd()*(gb[d]-x[i][d]);
                x[i][d]+=v[i][d];
                x[i][d]=max(0.0,min(1.0,x[i][d]));
            }
            double f=fitness(x[i]);
            if(f<pbf[i]){ pbf[i]=f; for(int d=0;d<D;d++) pb[i][d]=x[i][d]; }
            if(f<gbf){ gbf=f; for(int d=0;d<D;d++) gb[d]=x[i][d]; }
        }
        if(it%40==0) cout<<"Iteration "<<it<<" best fitness = "<<gbf<<"\n";
    }

    double u[NP][NM];
    allocation(gb,u);
    cout<<"\nOptimized production plan (units):\n";
    cout<<"Product      M1      M2      M3\n";
    double cost=0, load[NM]={0};
    for(int p=0;p<NP;p++){
        cout<<setw(8)<<left<<prod[p]<<right;
        for(int m=0;m<NM;m++){
            cout<<setw(8)<<u[p][m];
            cost+=u[p][m]*pcost[p][m];
            load[m]+=u[p][m]*ptime[p][m];
        }
        cout<<"\n";
    }
    cout<<"\nMachine time used:\n";
    for(int m=0;m<NM;m++)
        cout<<"  M"<<m+1<<" : "<<load[m]<<" / "<<capMin[m]<<" min\n";
    cout<<"Total production cost = Rs "<<cost<<"\n";
    cout<<"Completion time       = "<<*max_element(load,load+NM)<<" min\n";
    return 0;
}
