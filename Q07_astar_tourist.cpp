#include<bits/stdc++.h>
using namespace std;

const int N=8;
string spot[N]={"Hotel","Museum","Fort","Lake","Temple","Market","Garden","Beach"};
int hval[N]={11,10,8,7,6,4,3,0};   // estimated distance to Beach
int dist[N][N];

void road(int a,int b,int d){ dist[a][b]=dist[b][a]=d; }

struct Node{
    int id, g, f;
};

int main(){
    road(0,1,3); road(0,2,5); road(0,3,7);
    road(1,4,6); road(1,2,3);
    road(2,5,4);
    road(3,5,3); road(3,6,7);
    road(4,7,7);
    road(5,7,6); road(5,6,2);
    road(6,7,3);

    int start=0, goal=7;
    int g[N], par[N];
    bool closed[N]={false};
    for(int i=0;i<N;i++){ g[i]=1e9; par[i]=-1; }

    vector<Node> open;
    vector<int> closedList;
    g[start]=0;
    open.push_back({start,0,hval[start]});

    int step=0;
    while(!open.empty()){
        step++;
        // sort open list by f, take the first
        sort(open.begin(),open.end(),[](Node a,Node b){ return a.f<b.f; });
        Node cur=open[0];
        open.erase(open.begin());
        if(closed[cur.id]) continue;
        closed[cur.id]=true;
        closedList.push_back(cur.id);

        if(cur.id!=goal){
            for(int v=0;v<N;v++){
                if(dist[cur.id][v]==0 || closed[v]) continue;
                int ng=g[cur.id]+dist[cur.id][v];
                if(ng<g[v]){
                    g[v]=ng;
                    par[v]=cur.id;
                    // remove old entry of v if present
                    for(int i=0;i<open.size();i++)
                        if(open[i].id==v){ open.erase(open.begin()+i); break; }
                    open.push_back({v,ng,ng+hval[v]});
                }
            }
        }

        cout<<"Step "<<step<<" -> visit "<<spot[cur.id]<<"\n";
        cout<<"   OPEN   : ";
        for(auto &x:open) cout<<spot[x.id]<<"(g="<<x.g<<",f="<<x.f<<") ";
        cout<<"\n   CLOSED : ";
        for(int x:closedList) cout<<spot[x]<<" ";
        cout<<"\n";

        if(cur.id==goal) break;
    }

    vector<int> route;
    for(int v=goal;v!=-1;v=par[v]) route.push_back(v);
    reverse(route.begin(),route.end());
    cout<<"\nRecommended route: ";
    for(int i=0;i<route.size();i++){
        cout<<spot[route[i]];
        if(i+1<route.size()) cout<<" -> ";
    }
    cout<<"\nTotal distance: "<<g[goal]<<" km\n";
    return 0;
}
