#include<bits/stdc++.h>
using namespace std;

// 4 signals at a junction (North, South, East, West) share one cycle.
// gene i = green time of signal i in seconds
const int NS=4;
string dir[NS]={"North","South","East","West"};
double flow[NS]={350,250,400,150};   // vehicles per hour
const double SAT=1800;               // max vehicles per hour when green
const double LOST=12;                // lost time per cycle (amber etc.)
const int GMIN=10, GMAX=60;
const int POP=40, GEN=150;

double rnd(){ return (double)rand()/RAND_MAX; }

// average waiting time per vehicle (Webster delay formula)
double avgWait(vector<int> &g){
    double C=LOST;
    for(int i=0;i<NS;i++) C+=g[i];
    double total=0, veh=0;
    for(int i=0;i<NS;i++){
        double lam=g[i]/C;          // green ratio
        double q=flow[i]/3600.0;    // vehicles per second
        double s=SAT/3600.0;
        double x=q/(s*lam);         // degree of saturation
        if(x>=0.98) return 9999;    // queue never clears
        double d=C*(1-lam)*(1-lam)/(2*(1-lam*x)) + x*x/(2*q*(1-x));
        total+=d*flow[i];
        veh+=flow[i];
    }
    return total/veh;
}

int clampG(int v){ return max(GMIN,min(GMAX,v)); }

vector<int> pick(vector<vector<int>> &pop){
    int a=rand()%POP, b=rand()%POP;
    return avgWait(pop[a])<avgWait(pop[b]) ? pop[a] : pop[b];
}

void showTiming(vector<int> &g){
    int C=LOST;
    for(int i=0;i<NS;i++){
        cout<<"  "<<setw(6)<<left<<dir[i]<<" green = "<<g[i]<<" s\n";
        C+=g[i];
    }
    cout<<"  cycle length = "<<C<<" s\n";
}

int main(){
    srand(time(0));
    cout<<fixed<<setprecision(2);

    vector<vector<int>> pop(POP,vector<int>(NS));
    for(auto &c:pop)
        for(int i=0;i<NS;i++) c[i]=GMIN+rand()%(GMAX-GMIN+1);

    vector<int> best=pop[0];
    for(int g=0;g<GEN;g++){
        for(auto &c:pop) if(avgWait(c)<avgWait(best)) best=c;
        if(g%25==0) cout<<"Gen "<<setw(3)<<g<<"  avg wait = "<<avgWait(best)<<" s\n";

        vector<vector<int>> np;
        np.push_back(best);
        while(np.size()<POP){
            vector<int> a=pick(pop), b=pick(pop), ch(NS);
            double alpha=rnd();
            for(int i=0;i<NS;i++)                       // blend crossover
                ch[i]=clampG((int)round(alpha*a[i]+(1-alpha)*b[i]));
            for(int i=0;i<NS;i++)
                if(rnd()<0.2) ch[i]=clampG(ch[i]+rand()%11-5);   // mutation +-5 s
            np.push_back(ch);
        }
        pop=np;
    }

    vector<int> initial(NS,35);   // current fixed timing
    cout<<"\nInitial timing (fixed 35 s each):\n";
    showTiming(initial);
    cout<<"  average waiting time = "<<avgWait(initial)<<" s\n";

    cout<<"\nOptimized timing (GA):\n";
    showTiming(best);
    cout<<"  average waiting time = "<<avgWait(best)<<" s\n";
    return 0;
}
