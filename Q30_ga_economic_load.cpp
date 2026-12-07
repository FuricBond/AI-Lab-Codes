#include<bits/stdc++.h>
using namespace std;

const int G=5;
// cost of generator i = a*P^2 + b*P + c   (Rs per hour)
double a[G]={0.0070,0.0095,0.0090,0.0090,0.0080};
double b[G]={7.0,10.0,8.5,11.0,10.5};
double c[G]={240,200,220,200,220};
double pmin[G]={50,40,40,30,30};
double pmax[G]={200,150,180,120,150};
const double DEMAND=500;   // MW

const int POP=50, GEN=200;

double rnd(){ return (double)rand()/RAND_MAX; }

double totalCost(vector<double> &p){
    double s=0;
    for(int i=0;i<G;i++) s+=a[i]*p[i]*p[i]+b[i]*p[i]+c[i];
    return s;
}

// shift outputs so that total = demand, keeping limits
void repair(vector<double> &p){
    for(int it=0;it<100;it++){
        double sum=0;
        for(int i=0;i<G;i++) sum+=p[i];
        double diff=DEMAND-sum;
        if(fabs(diff)<1e-4) break;
        for(int i=0;i<G;i++){
            p[i]+=diff/G;
            p[i]=max(pmin[i],min(pmax[i],p[i]));
        }
    }
}

double fitness(vector<double> &p){
    double sum=0;
    for(int i=0;i<G;i++) sum+=p[i];
    return totalCost(p)+1000*fabs(sum-DEMAND);   // penalty if demand not met
}

vector<double> pick(vector<vector<double>> &pop){
    int x=rand()%POP, y=rand()%POP;
    return fitness(pop[x])<fitness(pop[y]) ? pop[x] : pop[y];
}

int main(){
    srand(time(0));
    cout<<fixed<<setprecision(2);

    vector<vector<double>> pop(POP,vector<double>(G));
    for(auto &p:pop){
        for(int i=0;i<G;i++) p[i]=pmin[i]+rnd()*(pmax[i]-pmin[i]);
        repair(p);
    }

    vector<double> best=pop[0];
    for(int g=0;g<GEN;g++){
        for(auto &p:pop) if(fitness(p)<fitness(best)) best=p;
        if(g%40==0) cout<<"Generation "<<g<<" cost = Rs "<<totalCost(best)<<"/hr\n";

        vector<vector<double>> np;
        np.push_back(best);
        while(np.size()<POP){
            vector<double> x=pick(pop), y=pick(pop), ch(G);
            double al=rnd();
            for(int i=0;i<G;i++) ch[i]=al*x[i]+(1-al)*y[i];     // arithmetic crossover
            for(int i=0;i<G;i++)
                if(rnd()<0.2) ch[i]+= (rnd()-0.5)*20;            // mutation
            for(int i=0;i<G;i++) ch[i]=max(pmin[i],min(pmax[i],ch[i]));
            repair(ch);
            np.push_back(ch);
        }
        pop=np;
    }

    cout<<"\nEconomic load dispatch for demand = "<<DEMAND<<" MW\n";
    cout<<"Gen   Output(MW)   Limits        Cost(Rs/hr)\n";
    double sum=0;
    for(int i=0;i<G;i++){
        double ci=a[i]*best[i]*best[i]+b[i]*best[i]+c[i];
        cout<<"G"<<i+1<<"    "<<setw(8)<<best[i]<<"    ["<<pmin[i]<<","<<pmax[i]<<"]   "<<ci<<"\n";
        sum+=best[i];
    }
    cout<<"Total generation = "<<sum<<" MW\n";
    cout<<"Total cost       = Rs "<<totalCost(best)<<" per hour\n";
    return 0;
}
