#include<bits/stdc++.h>
using namespace std;

const int N=10, SRC=0, DST=9;
int cost[N][N];
const int POP=20, GEN=60;

double rnd(){ return (double)rand()/RAND_MAX; }

void addLink(int a,int b,int c){ cost[a][b]=cost[b][a]=c; }

int pathCost(vector<int> &p){
    int s=0;
    for(int i=0;i+1<p.size();i++) s+=cost[p[i]][p[i+1]];
    return s;
}

// random walk from s to DST (only real links are used)
vector<int> randomPath(int s){
    while(true){
        vector<int> p;
        p.push_back(s);
        vector<bool> vis(N,false);
        vis[s]=true;
        int u=s;
        while(u!=DST){
            vector<int> nb;
            for(int v=0;v<N;v++) if(cost[u][v] && !vis[v]) nb.push_back(v);
            if(nb.empty()) break;
            u=nb[rand()%nb.size()];
            vis[u]=true;
            p.push_back(u);
        }
        if(u==DST) return p;
    }
}

// if a router comes twice, cut the loop
vector<int> removeLoops(vector<int> p){
    vector<int> r;
    for(int x:p){
        auto it=find(r.begin(),r.end(),x);
        if(it!=r.end()) r.erase(it+1,r.end());
        else r.push_back(x);
    }
    return r;
}

// join parents at a router both of them pass through
vector<int> crossover(vector<int> &a,vector<int> &b){
    vector<int> common;
    for(int i=1;i+1<a.size();i++)
        if(find(b.begin(),b.end(),a[i])!=b.end()) common.push_back(a[i]);
    if(common.empty()) return a;
    int x=common[rand()%common.size()];
    vector<int> c;
    int i=0;
    while(a[i]!=x) c.push_back(a[i++]);
    int j=find(b.begin(),b.end(),x)-b.begin();
    while(j<b.size()) c.push_back(b[j++]);
    return removeLoops(c);
}

// replace the tail of the path with a new random route
void mutate(vector<int> &p){
    if(rnd()<0.3 && p.size()>2){
        int i=rand()%(p.size()-1);
        vector<int> c(p.begin(),p.begin()+i);
        vector<int> tail=randomPath(p[i]);
        c.insert(c.end(),tail.begin(),tail.end());
        p=removeLoops(c);
    }
}

void show(vector<int> &p){
    for(int i=0;i<p.size();i++){
        cout<<"R"<<p[i];
        if(i+1<p.size()) cout<<" -> ";
    }
}

int main(){
    srand(time(0));
    addLink(0,1,4); addLink(0,2,2); addLink(0,3,7);
    addLink(1,4,5); addLink(1,2,1);
    addLink(2,5,9); addLink(2,3,3);
    addLink(3,6,4); addLink(3,5,6);
    addLink(4,7,3); addLink(4,5,2);
    addLink(5,7,6); addLink(5,8,3);
    addLink(6,8,5); addLink(6,9,9);
    addLink(7,9,5); addLink(8,9,2);

    vector<vector<int>> pop(POP);
    for(auto &p:pop) p=randomPath(SRC);

    vector<int> best=pop[0];
    for(int g=0;g<GEN;g++){
        for(auto &p:pop) if(pathCost(p)<pathCost(best)) best=p;
        if(g%10==0){
            cout<<"Gen "<<setw(2)<<g<<"  best = ";
            show(best);
            cout<<"  cost "<<pathCost(best)<<"\n";
        }
        vector<vector<int>> np;
        np.push_back(best);
        while(np.size()<POP){
            int i=rand()%POP, j=rand()%POP;
            vector<int> p1 = pathCost(pop[i])<pathCost(pop[j]) ? pop[i] : pop[j];
            i=rand()%POP; j=rand()%POP;
            vector<int> p2 = pathCost(pop[i])<pathCost(pop[j]) ? pop[i] : pop[j];
            vector<int> ch=crossover(p1,p2);
            mutate(ch);
            np.push_back(ch);
        }
        pop=np;
    }
    for(auto &p:pop) if(pathCost(p)<pathCost(best)) best=p;

    cout<<"\nOptimized route: ";
    show(best);
    cout<<"\nTotal routing cost = "<<pathCost(best)<<"\n";
    return 0;
}
