#include<bits/stdc++.h>
using namespace std;

const int S=10, T=4;    // 10 subjects, 4 time slots
string sub[S]={"AI","ML","DBMS","OS","CN","SE","TOC","CD","DSA","Maths"};
string slotName[T]={"Mon 10AM","Mon 2PM","Tue 10AM","Tue 2PM"};
bool clash[S][S];
const int ROOMS=3;      // at most 3 exams can run in one slot

double tau[S][T];
const int ANTS=15, IT=60;
const double ALPHA=1, BETA=2, RHO=0.2;

double rnd(){ return (double)rand()/RAND_MAX; }

void common(int a,int b){ clash[a][b]=clash[b][a]=true; }

int conflicts(vector<int> &tt){
    int c=0;
    for(int i=0;i<S;i++)
        for(int j=i+1;j<S;j++)
            if(clash[i][j] && tt[i]==tt[j]) c++;
    return c;
}

int penalty(vector<int> &tt){
    int cnt[T]={0}, extra=0;
    for(int i=0;i<S;i++) cnt[tt[i]]++;
    for(int t=0;t<T;t++) if(cnt[t]>ROOMS) extra+=cnt[t]-ROOMS;
    return 10*conflicts(tt)+5*extra;
}

// ant gives a slot to each subject one after another
vector<int> antTimetable(){
    vector<int> tt(S,-1);
    for(int s=0;s<S;s++){
        double p[T], sum=0;
        for(int t=0;t<T;t++){
            int bad=0, cnt=0;
            for(int o=0;o<s;o++){
                if(tt[o]==t && clash[s][o]) bad++;
                if(tt[o]==t) cnt++;
            }
            if(cnt>=ROOMS) bad++;
            double eta=1.0/(1+3*bad);   // slots with no clash look better
            p[t]=pow(tau[s][t],ALPHA)*pow(eta,BETA);
            sum+=p[t];
        }
        double r=rnd()*sum;
        int pick=T-1;
        for(int t=0;t<T;t++){
            r-=p[t];
            if(r<=0){ pick=t; break; }
        }
        tt[s]=pick;
    }
    return tt;
}

int main(){
    srand(time(0));
    common(0,1); common(0,8); common(1,9); common(2,5);
    common(3,4); common(3,7); common(4,5); common(6,7);
    common(8,2); common(9,6); common(0,3); common(1,4);
    common(2,3); common(5,8); common(0,9);

    for(int s=0;s<S;s++) for(int t=0;t<T;t++) tau[s][t]=1;

    vector<int> best;
    int bestP=INT_MAX;
    for(int it=0;it<IT;it++){
        vector<vector<int>> all;
        for(int a=0;a<ANTS;a++){
            all.push_back(antTimetable());
            int p=penalty(all.back());
            if(p<bestP){ bestP=p; best=all.back(); }
        }
        for(int s=0;s<S;s++) for(int t=0;t<T;t++) tau[s][t]*=(1-RHO);
        for(auto &tt:all){
            double add=1.0/(1+penalty(tt));   // fewer conflicts -> more pheromone
            for(int s=0;s<S;s++) tau[s][tt[s]]+=add;
        }
        if(it%10==0) cout<<"Iteration "<<it<<" best penalty = "<<bestP<<"\n";
    }

    cout<<"\nOptimized Examination Timetable:\n";
    for(int t=0;t<T;t++){
        cout<<"  "<<setw(9)<<left<<slotName[t]<<": ";
        for(int s=0;s<S;s++) if(best[s]==t) cout<<sub[s]<<" ";
        cout<<"\n";
    }
    cout<<"\nSubjects with common students in same slot = "<<conflicts(best)<<"\n";
    cout<<"Total penalty = "<<bestP<<"\n";
    return 0;
}
