#include<bits/stdc++.h>
using namespace std;

const int K=8;              // number of sensors
const double AREA=50;       // 50 x 50 field
const double RAD=10;        // sensing radius
const int D=2*K;            // particle = (x1,y1,x2,y2,...)

const int P=30, IT=150;
const double w=0.7, c1=1.5, c2=1.5;
double x[P][D], v[P][D], pb[P][D], pbf[P];
double gb[D], gbf=-1;

double rnd(){ return (double)rand()/RAND_MAX; }

// percentage of grid points that are inside some sensor's range
double coverage(double s[]){
    int cov=0, tot=0;
    for(int i=0;i<=50;i++)
        for(int j=0;j<=50;j++){
            tot++;
            for(int k=0;k<K;k++){
                double dx=s[2*k]-i, dy=s[2*k+1]-j;
                if(dx*dx+dy*dy<=RAD*RAD){ cov++; break; }
            }
        }
    return 100.0*cov/tot;
}

int main(){
    srand(time(0));
    cout<<fixed<<setprecision(2);

    for(int i=0;i<P;i++){
        for(int d=0;d<D;d++){
            x[i][d]=rnd()*AREA;
            v[i][d]=(rnd()-0.5)*4;
            pb[i][d]=x[i][d];
        }
        pbf[i]=coverage(x[i]);
        if(pbf[i]>gbf){ gbf=pbf[i]; for(int d=0;d<D;d++) gb[d]=x[i][d]; }
    }
    double start=gbf;

    for(int it=0;it<IT;it++){
        for(int i=0;i<P;i++){
            for(int d=0;d<D;d++){
                v[i][d]=w*v[i][d]+c1*rnd()*(pb[i][d]-x[i][d])+c2*rnd()*(gb[d]-x[i][d]);
                v[i][d]=max(-5.0,min(5.0,v[i][d]));
                x[i][d]+=v[i][d];
                // boundary constraint
                if(x[i][d]<0){ x[i][d]=0; v[i][d]=0; }
                if(x[i][d]>AREA){ x[i][d]=AREA; v[i][d]=0; }
            }
            double f=coverage(x[i]);
            if(f>pbf[i]){ pbf[i]=f; for(int d=0;d<D;d++) pb[i][d]=x[i][d]; }
            if(f>gbf){ gbf=f; for(int d=0;d<D;d++) gb[d]=x[i][d]; }
        }
        if(it%25==0) cout<<"Iteration "<<it<<" coverage = "<<gbf<<"%\n";
    }

    cout<<"\nOptimized sensor positions:\n";
    for(int k=0;k<K;k++)
        cout<<"  Sensor "<<k+1<<" : ("<<gb[2*k]<<", "<<gb[2*k+1]<<")\n";
    cout<<"Best coverage of initial swarm = "<<start<<"%\n";
    cout<<"Final coverage after PSO       = "<<gbf<<"%\n";

    cout<<"\nField map (S = sensor, + = covered, . = not covered):\n";
    for(int j=50;j>=0;j-=2){
        for(int i=0;i<=50;i+=2){
            char ch='.';
            for(int k=0;k<K;k++){
                double dx=gb[2*k]-i, dy=gb[2*k+1]-j;
                if(fabs(dx)<=1 && fabs(dy)<=1){ ch='S'; break; }
                if(dx*dx+dy*dy<=RAD*RAD) ch='+';
            }
            cout<<ch;
        }
        cout<<"\n";
    }
    return 0;
}
