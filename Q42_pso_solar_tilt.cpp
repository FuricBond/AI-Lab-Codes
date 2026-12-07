#include<bits/stdc++.h>
using namespace std;

const double PI=acos(-1.0);
const double LAT=28.6;                 // latitude of the plant (Delhi)
const double AMIN=0, AMAX=60;          // allowed tilt range (degrees)
int midDay[12]={17,47,75,105,135,162,198,228,258,288,318,344};
int days[12]  ={31,28,31,30,31,30,31,31,30,31,30,31};
double sunH[12]={4.0,5.0,6.0,6.8,7.0,6.5,5.2,5.0,5.5,5.3,4.5,3.8};  // kWh/m2/day on flat ground
const double AREA=1.6, EFF=0.18;      // one panel

const int P=20, IT=60;
const double w=0.7, c1=1.5, c2=1.5;

double rnd(){ return (double)rand()/RAND_MAX; }
double rad(double d){ return d*PI/180; }

// yearly energy (kWh) of one panel at tilt angle beta
double energy(double beta){
    double total=0;
    for(int m=0;m<12;m++){
        double dec=23.45*sin(rad(360.0/365*(284+midDay[m])));   // sun declination
        double tilted=cos(rad(LAT-dec-beta));
        double flat=cos(rad(LAT-dec));
        double ratio=max(0.0,tilted/flat);
        total+=sunH[m]*ratio*days[m]*AREA*EFF;
    }
    return total;
}

int main(){
    srand(time(0));
    cout<<fixed<<setprecision(2);

    double x[P], v[P], pb[P], pbf[P];
    double gb=0, gbf=-1;
    for(int i=0;i<P;i++){
        x[i]=AMIN+rnd()*(AMAX-AMIN);
        v[i]=(rnd()-0.5)*5;
        pb[i]=x[i];
        pbf[i]=energy(x[i]);
        if(pbf[i]>gbf){ gbf=pbf[i]; gb=x[i]; }
    }
    double initAngle=x[0];

    for(int it=0;it<IT;it++){
        for(int i=0;i<P;i++){
            v[i]=w*v[i]+c1*rnd()*(pb[i]-x[i])+c2*rnd()*(gb-x[i]);
            x[i]+=v[i];
            x[i]=max(AMIN,min(AMAX,x[i]));
            double f=energy(x[i]);
            if(f>pbf[i]){ pbf[i]=f; pb[i]=x[i]; }
            if(f>gbf){ gbf=f; gb=x[i]; }
        }
        if(it%10==0) cout<<"Iteration "<<setw(2)<<it<<"  best angle = "<<gb<<" deg  energy = "<<gbf<<" kWh/yr\n";
    }

    cout<<"\nFlat panel (0 deg)         : "<<energy(0)<<" kWh per year\n";
    cout<<"Initial angle ("<<initAngle<<" deg) : "<<energy(initAngle)<<" kWh per year\n";
    cout<<"Optimal tilt angle         : "<<gb<<" deg\n";
    cout<<"Maximum estimated energy   : "<<gbf<<" kWh per year\n";
    cout<<"Gain over flat panel       : "<<(gbf-energy(0))/energy(0)*100<<" %\n";
    return 0;
}
