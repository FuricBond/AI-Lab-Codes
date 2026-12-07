#include<bits/stdc++.h>
using namespace std;

const int R=20, C=40;
int img[R][C];
double hist[256];

const int P=20, IT=50;
const double w=0.7, c1=1.5, c2=1.5;

double rnd(){ return (double)rand()/RAND_MAX; }

// make a test "scan": dark background, grey organ, bright spot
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

// Otsu between-class variance for 2 thresholds (3 regions)
double otsu(int t1,int t2){
    if(t1>t2) swap(t1,t2);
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
        wc/=total;
        var+=wc*(mc-mT)*(mc-mT);
    }
    return var;
}

char shade(int val){
    string s=" .:-=+*#%@";
    return s[val*10/256];
}

int main(){
    srand(3);
    makeImage();
    srand(time(0));
    for(int i=0;i<R;i++) for(int j=0;j<C;j++) hist[img[i][j]]++;

    double x[P][2], v[P][2], pb[P][2], pbf[P];
    double gb[2], gbf=-1;
    for(int i=0;i<P;i++){
        for(int d=0;d<2;d++){ x[i][d]=rnd()*255; v[i][d]=0; pb[i][d]=x[i][d]; }
        pbf[i]=otsu((int)x[i][0],(int)x[i][1]);
        if(pbf[i]>gbf){ gbf=pbf[i]; gb[0]=x[i][0]; gb[1]=x[i][1]; }
    }

    for(int it=0;it<IT;it++){
        for(int i=0;i<P;i++){
            for(int d=0;d<2;d++){
                v[i][d]=w*v[i][d]+c1*rnd()*(pb[i][d]-x[i][d])+c2*rnd()*(gb[d]-x[i][d]);
                x[i][d]+=v[i][d];
                x[i][d]=max(0.0,min(254.0,x[i][d]));
            }
            double f=otsu((int)x[i][0],(int)x[i][1]);
            if(f>pbf[i]){ pbf[i]=f; pb[i][0]=x[i][0]; pb[i][1]=x[i][1]; }
            if(f>gbf){ gbf=f; gb[0]=x[i][0]; gb[1]=x[i][1]; }
        }
        if(it%10==0) cout<<"Iteration "<<it<<" variance = "<<gbf<<"\n";
    }

    int t1=(int)gb[0], t2=(int)gb[1];
    if(t1>t2) swap(t1,t2);
    cout<<"\nOptimal thresholds: T1 = "<<t1<<", T2 = "<<t2<<"\n";
    cout<<"Between-class variance = "<<gbf<<"\n";

    cout<<"\nOriginal image (darker char = lower intensity):\n";
    for(int i=0;i<R;i++){
        for(int j=0;j<C;j++) cout<<shade(img[i][j]);
        cout<<"\n";
    }

    int cnt[3]={0};
    cout<<"\nSegmented image ( . background   o organ   # bright region ):\n";
    for(int i=0;i<R;i++){
        for(int j=0;j<C;j++){
            int k = img[i][j]<=t1 ? 0 : (img[i][j]<=t2 ? 1 : 2);
            cnt[k]++;
            cout<<(k==0 ? '.' : (k==1 ? 'o' : '#'));
        }
        cout<<"\n";
    }
    cout<<"\nPixels -> background: "<<cnt[0]<<", organ: "<<cnt[1]<<", bright: "<<cnt[2]<<"\n";
    return 0;
}
