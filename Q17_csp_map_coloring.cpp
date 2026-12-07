#include<bits/stdc++.h>
using namespace std;

const int N=7;
string state[N]={"Maharashtra","Gujarat","Madhya Pradesh","Chhattisgarh","Telangana","Karnataka","Goa"};
string colour[4]={"Red","Green","Blue","Yellow"};
bool adj[N][N];
int col[N];

void border(int a,int b){ adj[a][b]=adj[b][a]=true; }

bool safe(int s,int c){
    for(int i=0;i<N;i++)
        if(adj[s][i] && col[i]==c) return false;
    return true;
}

bool colorMap(int s){
    if(s==N) return true;
    for(int c=0;c<4;c++){
        if(safe(s,c)){
            col[s]=c;
            if(colorMap(s+1)) return true;
            col[s]=-1;   // backtrack
        }
    }
    return false;
}

int main(){
    border(0,1); border(0,2); border(0,3); border(0,4); border(0,5); border(0,6);
    border(1,2);
    border(2,3);
    border(3,4);
    border(4,5);
    border(5,6);

    for(int i=0;i<N;i++) col[i]=-1;

    if(colorMap(0)){
        cout<<"Map colouring:\n";
        for(int i=0;i<N;i++)
            cout<<"  "<<setw(16)<<left<<state[i]<<" -> "<<colour[col[i]]<<"\n";

        cout<<"\nCheck (neighbours have different colours):\n";
        for(int i=0;i<N;i++)
            for(int j=i+1;j<N;j++)
                if(adj[i][j])
                    cout<<"  "<<state[i]<<"("<<colour[col[i]]<<") - "<<state[j]<<"("<<colour[col[j]]<<")\n";
    }
    else cout<<"Not possible with 4 colours\n";
    return 0;
}
