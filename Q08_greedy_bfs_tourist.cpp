#include<bits/stdc++.h>
using namespace std;

const int N=8;
string spot[N]={"Hotel","Museum","Fort","Lake","Temple","Market","Garden","Beach"};
int hval[N]={11,10,8,7,6,4,3,0};   // straight line distance to Beach
int dist[N][N];

void road(int a,int b,int d){ dist[a][b]=dist[b][a]=d; }

int main(){
    road(0,1,3); road(0,2,5); road(0,3,7);
    road(1,4,6); road(1,2,3);
    road(2,5,4);
    road(3,5,3); road(3,6,7);
    road(4,7,7);
    road(5,7,6); road(5,6,2);
    road(6,7,3);

    int start=0, goal=7;
    int par[N];
    bool visited[N]={false};
    for(int i=0;i<N;i++) par[i]=-1;

    // greedy best first: always pick the node with smallest h(n)
    // priority queue with min h on top
    priority_queue<pair<int,int>, vector<pair<int,int>>, greater<pair<int,int>>> pq;
    pq.push({hval[start],start});
    visited[start]=true;
    vector<int> order;

    while(!pq.empty()){
        int u=pq.top().second;
        pq.pop();
        order.push_back(u);
        cout<<"Visiting "<<spot[u]<<" (h = "<<hval[u]<<")\n";
        if(u==goal) break;
        for(int v=0;v<N;v++){
            if(dist[u][v] && !visited[v]){
                visited[v]=true;
                par[v]=u;
                pq.push({hval[v],v});
                cout<<"   added "<<spot[v]<<" (h = "<<hval[v]<<")\n";
            }
        }
    }

    vector<int> route;
    int total=0;
    for(int v=goal;v!=-1;v=par[v]) route.push_back(v);
    reverse(route.begin(),route.end());

    cout<<"\nRoute: ";
    for(int i=0;i<route.size();i++){
        cout<<spot[route[i]];
        if(i+1<route.size()){
            cout<<" -> ";
            total+=dist[route[i]][route[i+1]];
        }
    }
    cout<<"\nTotal distance: "<<total<<" km\n";
    cout<<"(Greedy BFS only looks at h(n), so the route is found fast but may not be the shortest)\n";
    return 0;
}
