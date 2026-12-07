#include<bits/stdc++.h>
using namespace std;

const int F=20, NS=200, TRAIN=140;
double X[NS][F];
int Y[NS];

const int P=20, IT=50;
const double w=0.7, c1=1.5, c2=1.5, VMAX=4;
int x[P][F], pb[P][F], gb[F];
double v[P][F], pbf[P], gbf=-1;

double rnd(){ return (double)rand()/RAND_MAX; }
double noise(){ return rnd()+rnd()+rnd()+rnd()-2; }

void makeData(){
    for(int i=0;i<NS;i++){
        Y[i]=i%2;
        for(int f=0;f<5;f++) X[i][f]=Y[i]*0.8+noise();   // useful
        X[i][5]=X[i][0]+0.1*noise();                      // redundant
        X[i][6]=X[i][1]+0.1*noise();
        for(int f=7;f<F;f++) X[i][f]=3*noise();           // irrelevant
    }
}

// nearest centroid classifier on chosen features
double accuracy(int m[]){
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

double fitness(int m[]){
    int k=0;
    for(int f=0;f<F;f++) k+=m[f];
    if(k==0) return 0;
    return 0.9*accuracy(m)+0.1*(1-(double)k/F);
}

double sigmoid(double z){ return 1.0/(1.0+exp(-z)); }

int main(){
    srand(5);
    makeData();
    srand(time(0));

    for(int i=0;i<P;i++){
        for(int f=0;f<F;f++){
            x[i][f]=rand()%2;
            v[i][f]=(rnd()-0.5)*2;
            pb[i][f]=x[i][f];
        }
        pbf[i]=fitness(x[i]);
        if(pbf[i]>gbf){ gbf=pbf[i]; for(int f=0;f<F;f++) gb[f]=x[i][f]; }
    }

    for(int it=0;it<IT;it++){
        for(int i=0;i<P;i++){
            for(int f=0;f<F;f++){
                v[i][f]=w*v[i][f]+c1*rnd()*(pb[i][f]-x[i][f])+c2*rnd()*(gb[f]-x[i][f]);
                v[i][f]=max(-VMAX,min(VMAX,v[i][f]));
                // binary PSO: velocity -> probability of bit being 1
                x[i][f] = (rnd()<sigmoid(v[i][f])) ? 1 : 0;
            }
            double fit=fitness(x[i]);
            if(fit>pbf[i]){ pbf[i]=fit; for(int f=0;f<F;f++) pb[i][f]=x[i][f]; }
            if(fit>gbf){ gbf=fit; for(int f=0;f<F;f++) gb[f]=x[i][f]; }
        }
        if(it%10==0) cout<<"Iteration "<<it<<" gBest fitness = "<<gbf<<"\n";
    }

    int all[F], k=0;
    for(int f=0;f<F;f++){ all[f]=1; k+=gb[f]; }

    cout<<"\nBest feature vector : ";
    for(int f=0;f<F;f++) cout<<gb[f];
    cout<<"\nSelected features   : ";
    for(int f=0;f<F;f++) if(gb[f]) cout<<"f"<<f+1<<" ";
    cout<<"\n\nAll 20 features     -> accuracy "<<accuracy(all)*100<<" %\n";
    cout<<k<<" selected features -> accuracy "<<accuracy(gb)*100<<" %\n";
    return 0;
}
