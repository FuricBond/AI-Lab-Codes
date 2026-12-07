#include<bits/stdc++.h>
using namespace std;

const int N=11;   // 0 = warehouse, 1..10 = customers
int px[N]={50,20,80,10,90,40,70,30,60,15,85};
int py[N]={50,30,20,70,60,90,85,10,40,50,40};
double d[N][N];

const int POP=50, GEN=150;
const double MUT=0.5;

double rnd(){ return (double)rand()/RAND_MAX; }

double routeLen(vector<int> &r){
    double s=d[0][r[0]];
    for(int i=0;i+1<r.size();i++) s+=d[r[i]][r[i+1]];
    s+=d[r.back()][0];
    return s;
}

double fitness(vector<int> &r){ return 1.0/routeLen(r); }

// tournament selection of size 3
vector<int> pick(vector<vector<int>> &pop){
    int best=rand()%POP;
    for(int k=0;k<2;k++){
        int c=rand()%POP;
        if(fitness(pop[c])>fitness(pop[best])) best=c;
    }
    return pop[best];
}

// order crossover (OX): copy a slice from parent a, fill the rest in parent b's order
vector<int> crossover(vector<int> &a,vector<int> &b){
    int n=a.size();
    int l=rand()%n, r=rand()%n;
    if(l>r) swap(l,r);
    vector<int> c(n,-1);
    vector<bool> used(N,false);
    for(int i=l;i<=r;i++){ c[i]=a[i]; used[a[i]]=true; }
    int pos=(r+1)%n;
    for(int k=0;k<n;k++){
        int gene=b[(r+1+k)%n];
        if(!used[gene]){
            c[pos]=gene;
            used[gene]=true;
            pos=(pos+1)%n;
        }
    }
    return c;
}

// inversion mutation: reverse a part of the route
void mutate(vector<int> &r){
    if(rnd()<MUT){
        int i=rand()%r.size(), j=rand()%r.size();
        if(i>j) swap(i,j);
        reverse(r.begin()+i,r.begin()+j+1);
    }
}

int main(){
    srand(time(0));
    for(int i=0;i<N;i++)
        for(int j=0;j<N;j++)
            d[i][j]=sqrt((px[i]-px[j])*(px[i]-px[j])+(py[i]-py[j])*(py[i]-py[j]));

    vector<int> base;
    for(int i=1;i<N;i++) base.push_back(i);

    vector<vector<int>> pop(POP);
    for(int i=0;i<POP;i++){
        pop[i]=base;
        random_shuffle(pop[i].begin(),pop[i].end());
    }

    vector<int> best=pop[0];
    vector<double> history;

    for(int g=0;g<GEN;g++){
        for(auto &r:pop)
            if(routeLen(r)<routeLen(best)) best=r;
        history.push_back(routeLen(best));

        vector<vector<int>> next;
        next.push_back(best);   // elitism
        while(next.size()<POP){
            vector<int> p1=pick(pop), p2=pick(pop);
            vector<int> child=crossover(p1,p2);
            mutate(child);
            next.push_back(child);
        }
        pop=next;
    }

    cout<<fixed<<setprecision(2);
    cout<<"Best delivery route:\nWarehouse -> ";
    for(int c:best) cout<<"C"<<c<<" -> ";
    cout<<"Warehouse\n";
    cout<<"Minimum distance = "<<routeLen(best)<<"\n";

    // simple text plot of best distance over generations
    cout<<"\nImprovement over generations:\n";
    for(int g=0;g<GEN;g+=10){
        int bar=(int)(history[g]/history[0]*50);
        cout<<"Gen "<<setw(3)<<g<<" | "<<string(bar,'#')<<" "<<history[g]<<"\n";
    }
    cout<<"Gen "<<setw(3)<<GEN-1<<" | "<<string((int)(history[GEN-1]/history[0]*50),'#')<<" "<<history[GEN-1]<<"\n";
    return 0;
}
