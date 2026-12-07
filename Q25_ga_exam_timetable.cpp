#include<bits/stdc++.h>
using namespace std;

const int S=10, DAYS=5, PER=3, T=DAYS*PER;
string sub[S]={"AI","ML","DBMS","OS","CN","SE","TOC","CD","DSA","Maths"};
bool clash[S][S];
const int POP=50, GEN=200;

double rnd(){ return (double)rand()/RAND_MAX; }

void common(int a,int b){ clash[a][b]=clash[b][a]=true; }

// chromosome: c[i] = slot (0..14) of subject i
int penalty(vector<int> &c){
    int p=0;
    for(int i=0;i<S;i++)
        for(int j=i+1;j<S;j++){
            if(!clash[i][j]) continue;
            if(c[i]==c[j]) p+=10;               // same time -> real conflict
            else if(c[i]/PER==c[j]/PER) p+=1;   // same day -> tiring for students
        }
    int cnt[T]={0};
    for(int i=0;i<S;i++) cnt[c[i]]++;
    for(int t=0;t<T;t++)
        if(cnt[t]>2) p+=3*(cnt[t]-2);           // too many exams in one slot
    return p;
}

double fitness(vector<int> &c){ return 1.0/(1+penalty(c)); }

int hardConflicts(vector<int> &c){
    int k=0;
    for(int i=0;i<S;i++)
        for(int j=i+1;j<S;j++)
            if(clash[i][j] && c[i]==c[j]) k++;
    return k;
}

vector<int> tournament(vector<vector<int>> &pop){
    int a=rand()%POP, b=rand()%POP, c=rand()%POP;
    int best=a;
    if(fitness(pop[b])>fitness(pop[best])) best=b;
    if(fitness(pop[c])>fitness(pop[best])) best=c;
    return pop[best];
}

int main(){
    srand(time(0));
    common(0,1); common(0,8); common(1,9); common(2,5);
    common(3,4); common(3,7); common(4,5); common(6,7);
    common(8,2); common(9,6); common(0,3); common(1,4);

    vector<vector<int>> pop(POP,vector<int>(S));
    for(auto &c:pop)
        for(int i=0;i<S;i++) c[i]=rand()%T;

    vector<int> best=pop[0];
    for(int g=0;g<GEN;g++){
        for(auto &c:pop) if(fitness(c)>fitness(best)) best=c;
        if(g%20==0)
            cout<<"Gen "<<setw(3)<<g<<"  penalty = "<<penalty(best)<<"  fitness = "<<fitness(best)<<"\n";

        vector<vector<int>> np;
        np.push_back(best);
        while(np.size()<POP){
            vector<int> a=tournament(pop), b=tournament(pop);
            int cut=rand()%S;
            vector<int> ch(S);
            for(int i=0;i<S;i++) ch[i] = (i<cut) ? a[i] : b[i];
            for(int i=0;i<S;i++)
                if(rnd()<0.05) ch[i]=rand()%T;   // mutation
            np.push_back(ch);
        }
        pop=np;
    }

    cout<<"\nOptimized Timetable\n";
    string slotName[PER]={"Morning","Afternoon","Evening"};
    for(int d=0;d<DAYS;d++){
        cout<<"Day "<<d+1<<": ";
        for(int s=0;s<PER;s++){
            cout<<slotName[s]<<"[";
            bool first=true;
            for(int i=0;i<S;i++)
                if(best[i]==d*PER+s){
                    if(!first) cout<<",";
                    cout<<sub[i];
                    first=false;
                }
            cout<<"]  ";
        }
        cout<<"\n";
    }
    cout<<"\nClashing subjects at same time = "<<hardConflicts(best)<<"\n";
    cout<<"Total penalty = "<<penalty(best)<<",  fitness = "<<fitness(best)<<"\n";
    return 0;
}
