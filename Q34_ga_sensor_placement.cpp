#include<bits/stdc++.h>
using namespace std;

const int W=50, H=50;     // area size
const int MAXS=15;        // at most 15 sensors
const double RAD=10;      // sensing range
const int POP=40, GEN=150;

double rnd(){ return (double)rand()/RAND_MAX; }

struct Sensor{ int on, x, y; };
typedef vector<Sensor> Chrom;

double coverage(Chrom &c){
    int covered=0, total=0;
    for(int i=0;i<=W;i+=2)
        for(int j=0;j<=H;j+=2){
            total++;
            for(auto &s:c)
                if(s.on && (s.x-i)*(s.x-i)+(s.y-j)*(s.y-j)<=RAD*RAD){ covered++; break; }
        }
    return 100.0*covered/total;
}

int countOn(Chrom &c){
    int k=0;
    for(auto &s:c) k+=s.on;
    return k;
}

// pairs of sensors sitting too close (mostly wasted area)
int overlaps(Chrom &c){
    int k=0;
    for(int i=0;i<MAXS;i++)
        for(int j=i+1;j<MAXS;j++){
            if(!c[i].on || !c[j].on) continue;
            double d=hypot(c[i].x-c[j].x,c[i].y-c[j].y);
            if(d<RAD) k++;
        }
    return k;
}

double fitness(Chrom &c){
    return coverage(c) - 2.0*countOn(c) - 1.0*overlaps(c);
}

Chrom pick(vector<Chrom> &pop,vector<double> &f){
    int a=rand()%POP, b=rand()%POP;
    return f[a]>f[b] ? pop[a] : pop[b];
}

int main(){
    srand(time(0));
    vector<Chrom> pop(POP,Chrom(MAXS));
    for(auto &c:pop)
        for(auto &s:c){ s.on=rand()%2; s.x=rand()%(W+1); s.y=rand()%(H+1); }

    vector<double> f(POP);
    Chrom best=pop[0];
    double bestF=-1e9;

    for(int g=0;g<GEN;g++){
        for(int i=0;i<POP;i++){
            f[i]=fitness(pop[i]);
            if(f[i]>bestF){ bestF=f[i]; best=pop[i]; }
        }
        if(g%30==0)
            cout<<"Gen "<<g<<"  coverage = "<<coverage(best)<<"%  sensors = "<<countOn(best)<<"\n";

        vector<Chrom> np;
        np.push_back(best);
        while(np.size()<POP){
            Chrom a=pick(pop,f), b=pick(pop,f), ch(MAXS);
            for(int i=0;i<MAXS;i++) ch[i] = (rand()%2) ? a[i] : b[i];
            for(auto &s:ch){
                if(rnd()<0.05) s.on=1-s.on;
                if(rnd()<0.1){
                    s.x=max(0,min(W,s.x+rand()%11-5));
                    s.y=max(0,min(H,s.y+rand()%11-5));
                }
            }
            np.push_back(ch);
        }
        pop=np;
    }

    cout<<"\nOptimized sensor positions:\n";
    int id=1;
    for(auto &s:best)
        if(s.on) cout<<"  Sensor "<<id++<<" at ("<<s.x<<", "<<s.y<<")\n";
    cout<<"Sensors used = "<<countOn(best)<<"\n";
    cout<<"Coverage     = "<<coverage(best)<<"%\n";

    // map: S = sensor, + = covered, . = not covered
    cout<<"\nCoverage map (each char = 2x2 units):\n";
    for(int j=H;j>=0;j-=2){
        for(int i=0;i<=W;i+=2){
            char ch='.';
            for(auto &s:best){
                if(!s.on) continue;
                if(abs(s.x-i)<=1 && abs(s.y-j)<=1){ ch='S'; break; }
                if((s.x-i)*(s.x-i)+(s.y-j)*(s.y-j)<=RAD*RAD) ch='+';
            }
            cout<<ch;
        }
        cout<<"\n";
    }
    return 0;
}
