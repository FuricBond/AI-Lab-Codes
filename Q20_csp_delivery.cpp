#include<bits/stdc++.h>
using namespace std;

const int L=10, V=5;

string loc[L]={"L1","L2","L3","L4","L5","L6","L7","L8","L9","L10"};
int weight[L]={30,25,40,20,35,15,45,30,20,25};   // package weight (kg)
int winS[L]  ={9,13,8,14,10,15,9,12,16,8};       // allowed delivery window
int winE[L]  ={11,15,10,17,12,18,12,14,18,9};

string veh[V]={"V1","V2","V3","V4","V5"};
int cap[V]   ={100,80,120,60,90};
int shS[V]   ={8,8,12,8,10};                     // vehicle working hours
int shE[V]   ={12,17,18,14,18};

int ans[L], load[V];
vector<int> order_;   // order in which variables are assigned

// vehicle must be on duty during the delivery window
bool timeOk(int l,int v){
    return shS[v]<winE[l] && winS[l]<shE[v];
}

bool solve(int k){
    if(k==L) return true;
    int l=order_[k];
    for(int v=0;v<V;v++){
        if(!timeOk(l,v)) continue;
        if(load[v]+weight[l]>cap[v]) continue;
        ans[l]=v;
        load[v]+=weight[l];
        if(solve(k+1)) return true;
        load[v]-=weight[l];
        ans[l]=-1;
    }
    return false;
}

int main(){
    // heavy packages first (they are harder to place)
    for(int i=0;i<L;i++){ order_.push_back(i); ans[i]=-1; }
    sort(order_.begin(),order_.end(),[](int a,int b){ return weight[a]>weight[b]; });

    if(!solve(0)){
        cout<<"No valid assignment\n";
        return 0;
    }

    cout<<"Location  Weight  Window    Vehicle\n";
    for(int i=0;i<L;i++)
        cout<<setw(6)<<left<<loc[i]<<"    "<<setw(4)<<weight[i]<<"    "
            <<setw(2)<<winS[i]<<"-"<<setw(2)<<winE[i]<<"     "<<veh[ans[i]]<<"\n";

    cout<<"\nVehicle summary:\n";
    for(int v=0;v<V;v++){
        cout<<"  "<<veh[v]<<" (shift "<<shS[v]<<"-"<<shE[v]<<", load "<<load[v]<<"/"<<cap[v]<<") : ";
        for(int i=0;i<L;i++) if(ans[i]==v) cout<<loc[i]<<" ";
        cout<<"\n";
    }
    return 0;
}
