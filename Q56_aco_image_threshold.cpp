#include<bits/stdc++.h>
using namespace std;

const int R=20, C=40;
int img[R][C];
double hist[256];
double tau1[256], tau2[256];   // pheromone for value of threshold 1 and threshold 2

const int ANTS=20, IT=60;
const double RHO=0.1;

double rnd(){ return (double)rand()/RAND_MAX; }

void makeImage(){
    for(int i=0;i<R;i++)
        for(int j=0;j<C;j++){
            int val=50;
            double d1=pow((i-10)/8.0,2)+pow((j-20)/16.0,2);
            double d2=pow((i-9)/3.0,2)+pow((j-25)/5.0,2);
            if(d1<=1) val=130;
            if(d2<=1) val=210;
            val+=rand()%41-20;
            img[i][j]=max(0,min(255,val));
        }
}

// segmentation quality = Otsu between-class variance (higher is better)
double quality(int t1,int t2){
    double total=R*C, mT=0;
    for(int k=0;k<256;k++) mT+=k*hist[k];
    mT/=total;
    int lo[3]={0,t1+1,t2+1}, hi[3]={t1,t2,255};
    double var=0;
    for(int c=0;c<3;c++){
        double wc=0, mc=0;
        for(int k=lo[c];k<=hi[c];k++){ wc+=hist[k]; mc+=k*hist[k]; }
        if(wc==0) continue;
        mc/=wc;
        var+=(wc/total)*(mc-mT)*(mc-mT);
    }
    return var;
}

int roulette(double tau[],int from,int to){
    double sum=0;
    for(int k=from;k<=to;k++) sum+=tau[k];
    double r=rnd()*sum;
    for(int k=from;k<=to;k++){
        r-=tau[k];
        if(r<=0) return k;
    }
    return to;
}

void printSegmented(int t1,int t2){
    for(int i=0;i<R;i++){
        for(int j=0;j<C;j++){
            if(img[i][j]<=t1) cout<<'.';
            else if(img[i][j]<=t2) cout<<'o';
            else cout<<'#';
        }
        cout<<"\n";
    }
}

int main(){
    srand(3);
    makeImage();
    srand(time(0));
    for(int i=0;i<R;i++) for(int j=0;j<C;j++) hist[img[i][j]]++;
    for(int k=0;k<256;k++){ tau1[k]=1; tau2[k]=1; }

    int b1=0, b2=0, f1=0, f2=0;
    double bestQ=-1, firstQ=-1;
    for(int it=0;it<IT;it++){
        vector<pair<int,int>> sol;
        vector<double> q;
        for(int a=0;a<ANTS;a++){
            int t1=roulette(tau1,1,250);        // ant picks first threshold
            int t2=roulette(tau2,t1+1,254);     // then a larger second threshold
            sol.push_back({t1,t2});
            q.push_back(quality(t1,t2));
            if(q.back()>bestQ){ bestQ=q.back(); b1=t1; b2=t2; }
        }
        if(it==0){ f1=sol[0].first; f2=sol[0].second; firstQ=q[0]; }   // a random first guess

        for(int k=0;k<256;k++){ tau1[k]*=(1-RHO); tau2[k]*=(1-RHO); }
        for(int a=0;a<ANTS;a++){
            double add=q[a]/bestQ;               // better segmentation -> more pheromone
            tau1[sol[a].first]+=add;
            tau2[sol[a].second]+=add;
        }
        if(it%10==0) cout<<"Iteration "<<it<<" best thresholds ("<<b1<<","<<b2<<") quality = "<<bestQ<<"\n";
    }

    string sh=" .:-=+*#%@";
    cout<<"\nOriginal image:\n";
    for(int i=0;i<R;i++){
        for(int j=0;j<C;j++) cout<<sh[img[i][j]*10/256];
        cout<<"\n";
    }
    cout<<"\nSegmented with a random ant's thresholds T1="<<f1<<", T2="<<f2<<" (quality "<<firstQ<<"):\n";
    printSegmented(f1,f2);
    cout<<"\nSegmented with ACO thresholds T1="<<b1<<", T2="<<b2<<" (quality "<<bestQ<<"):\n";
    printSegmented(b1,b2);
    return 0;
}
