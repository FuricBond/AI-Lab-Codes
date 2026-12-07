#include<bits/stdc++.h>
using namespace std;

const int E=7;
string emp[E]={"Asha","Bala","Chetan","Divya","Eshan","Farah","Gopal"};
string shiftName[3]={"Morning","Afternoon","Night"};
int need[3]={2,2,2};      // minimum staff in each shift

vector<int> avail[E];     // domain of each employee
int ans[E];
int cnt[3];

bool solve(int i){
    // shortage left must be fillable by remaining employees
    int shortage=0;
    for(int s=0;s<3;s++) shortage+=max(0,need[s]-cnt[s]);
    if(shortage > E-i) return false;

    if(i==E) return true;   // shortage is 0 here

    for(int s:avail[i]){
        ans[i]=s;
        cnt[s]++;
        if(solve(i+1)) return true;
        cnt[s]--;
        ans[i]=-1;
    }
    return false;
}

int main(){
    // 0 = morning, 1 = afternoon, 2 = night
    avail[0]={0,1};
    avail[1]={0,2};
    avail[2]={1,2};
    avail[3]={0};
    avail[4]={1};
    avail[5]={2,0};
    avail[6]={0,1,2};

    cout<<"Employee availability:\n";
    for(int i=0;i<E;i++){
        cout<<"  "<<setw(8)<<left<<emp[i]<<": ";
        for(int s:avail[i]) cout<<shiftName[s]<<" ";
        cout<<"\n";
    }
    cout<<"Minimum needed -> Morning "<<need[0]<<", Afternoon "<<need[1]<<", Night "<<need[2]<<"\n";

    if(!solve(0)){
        cout<<"\nNo valid schedule\n";
        return 0;
    }

    cout<<"\nShift Schedule:\n";
    for(int s=0;s<3;s++){
        cout<<"  "<<setw(10)<<left<<shiftName[s]<<": ";
        for(int i=0;i<E;i++) if(ans[i]==s) cout<<emp[i]<<" ";
        cout<<" ("<<cnt[s]<<" staff)\n";
    }
    return 0;
}
