#include<bits/stdc++.h>
using namespace std;

const int N=8;
string emp[N]={"Rahul","Priya","Amit","Sara","John","Neha","Vikas","Anu"};
int skill[N]={3,7,5,9,2,6,8,4};
string task[N]={"UI Design","Bug Fixing","Database","ML Model","Testing","API Dev","Security","Docs"};
int req[N]={4,3,7,9,2,6,8,1};

int score[N][N];
const int POP=40, GEN=150;

double rnd(){ return (double)rand()/RAND_MAX; }

// productivity of employee i on task j
// over skilled = small loss, under skilled = big loss
int compat(int i,int j){
    int diff=skill[i]-req[j];
    if(diff>=0) return 10-diff;
    return max(0,10+3*diff);
}

// chromosome: c[i] = task given to employee i (a permutation)
int fitness(vector<int> &c){
    int s=0;
    for(int i=0;i<N;i++) s+=score[i][c[i]];
    return s;
}

vector<int> pickParent(vector<vector<int>> &pop){
    vector<int> a=pop[rand()%POP], b=pop[rand()%POP];
    return fitness(a)>fitness(b) ? a : b;
}

// one point crossover, then fix repeated tasks so each task is used once
vector<int> crossover(vector<int> &a,vector<int> &b){
    int cut=1+rand()%(N-1);
    vector<int> c(N);
    for(int i=0;i<N;i++) c[i] = (i<cut) ? a[i] : b[i];

    vector<int> cnt(N,0);
    for(int x:c) cnt[x]++;
    vector<int> missing;
    for(int t=0;t<N;t++) if(cnt[t]==0) missing.push_back(t);
    int m=0;
    for(int i=cut;i<N;i++)
        if(cnt[c[i]]>1){
            cnt[c[i]]--;
            c[i]=missing[m++];
        }
    return c;
}

void mutate(vector<int> &c){
    if(rnd()<0.2) swap(c[rand()%N],c[rand()%N]);
}

int main(){
    srand(time(0));
    for(int i=0;i<N;i++)
        for(int j=0;j<N;j++) score[i][j]=compat(i,j);

    vector<vector<int>> pop(POP);
    for(auto &c:pop){
        for(int i=0;i<N;i++) c.push_back(i);
        random_shuffle(c.begin(),c.end());
    }

    vector<int> best=pop[0];
    for(int g=0;g<GEN;g++){
        for(auto &c:pop) if(fitness(c)>fitness(best)) best=c;
        if(g%25==0) cout<<"Generation "<<g<<" best productivity = "<<fitness(best)<<"\n";

        vector<vector<int>> np;
        np.push_back(best);
        while(np.size()<POP){
            vector<int> p1=pickParent(pop), p2=pickParent(pop);
            vector<int> ch=crossover(p1,p2);
            mutate(ch);
            np.push_back(ch);
        }
        pop=np;
    }
    for(auto &c:pop) if(fitness(c)>fitness(best)) best=c;

    cout<<"\nOptimal employee-task allocation:\n";
    cout<<left<<setw(10)<<"Employee"<<setw(7)<<"Skill"<<setw(12)<<"Task"<<setw(10)<<"Required"<<"Score\n";
    for(int i=0;i<N;i++)
        cout<<setw(10)<<emp[i]<<setw(7)<<skill[i]<<setw(12)<<task[best[i]]<<setw(10)<<req[best[i]]<<score[i][best[i]]<<"\n";
    cout<<"\nTotal productivity score = "<<fitness(best)<<" (max possible 80)\n";
    return 0;
}
