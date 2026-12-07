#include<bits/stdc++.h>
using namespace std;

const int D=4;    // 4 signals -> 4 green times
string dir[D]={"North","South","East","West"};
double flow[D]={350,250,400,150};   // vehicles per hour
const double SAT=1800, LOST=12;
const double GMIN=10, GMAX=60;

const int P=30, IT=100;
const double w=0.7, c1=1.5, c2=1.5;

double x[P][D], v[P][D], pb[P][D], pbf[P];
double gb[D], gbf=1e18;

double rnd(){ return (double)rand()/RAND_MAX; }

// average waiting time (Webster delay formula)
double avgWait(double g[]){
    double C=LOST;
    for(int i=0;i<D;i++) C+=g[i];
    double tot=0, veh=0;
    for(int i=0;i<D;i++){
        double lam=g[i]/C;
        double q=flow[i]/3600, s=SAT/3600;
        double xs=q/(s*lam);
        if(xs>=0.98) return 9999;
        double d=C*(1-lam)*(1-lam)/(2*(1-lam*xs)) + xs*xs/(2*q*(1-xs));
        tot+=d*flow[i];
        veh+=flow[i];
    }
    return tot/veh;
}

int main(){
    srand(time(0));
    cout<<fixed<<setprecision(2);

    for(int i=0;i<P;i++){
        for(int d=0;d<D;d++){
            x[i][d]=GMIN+rnd()*(GMAX-GMIN);
            v[i][d]=(rnd()-0.5)*10;
            pb[i][d]=x[i][d];
        }
        pbf[i]=avgWait(x[i]);
        if(pbf[i]<gbf){ gbf=pbf[i]; for(int d=0;d<D;d++) gb[d]=x[i][d]; }
    }

    vector<double> hist;
    for(int it=0;it<IT;it++){
        for(int i=0;i<P;i++){
            for(int d=0;d<D;d++){
                double r1=rnd(), r2=rnd();
                v[i][d]=w*v[i][d] + c1*r1*(pb[i][d]-x[i][d]) + c2*r2*(gb[d]-x[i][d]);
                v[i][d]=max(-10.0,min(10.0,v[i][d]));
                x[i][d]+=v[i][d];
                x[i][d]=max(GMIN,min(GMAX,x[i][d]));   // min / max green time
            }
            double f=avgWait(x[i]);
            if(f<pbf[i]){
                pbf[i]=f;
                for(int d=0;d<D;d++) pb[i][d]=x[i][d];
            }
            if(f<gbf){
                gbf=f;
                for(int d=0;d<D;d++) gb[d]=x[i][d];
            }
        }
        hist.push_back(gbf);
    }

    cout<<"Fitness (avg wait) over iterations:\n";
    for(int it=0;it<IT;it+=10){
        int bar=(int)(hist[it]/hist[0]*50);
        cout<<"Iter "<<setw(3)<<it<<" | "<<string(bar,'*')<<" "<<hist[it]<<" s\n";
    }
    cout<<"Iter "<<setw(3)<<IT-1<<" | "<<string((int)(hist[IT-1]/hist[0]*50),'*')<<" "<<hist[IT-1]<<" s\n";

    double C=LOST;
    cout<<"\nOptimal green durations:\n";
    for(int d=0;d<D;d++){
        cout<<"  "<<setw(6)<<left<<dir[d]<<": "<<gb[d]<<" s\n";
        C+=gb[d];
    }
    cout<<"  Cycle length = "<<C<<" s\n";
    cout<<"Minimum average waiting time = "<<gbf<<" s\n";

    double fixedT[D]={35,35,35,35};
    cout<<"(Fixed 35 s timing gives "<<avgWait(fixedT)<<" s)\n";
    return 0;
}
