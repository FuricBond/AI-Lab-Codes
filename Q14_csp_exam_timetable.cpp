#include<bits/stdc++.h>
using namespace std;

const int S=5, DAYS=3, SLOTS=4;
string sub[S]={"Artificial Intelligence","Computer Networks","DBMS","Operating Systems","Machine Learning"};
string slotTime[SLOTS]={"9-11 AM","11-1 PM","2-4 PM","4-6 PM"};

bool clash[S][S];   // true if some students have both subjects
int ans[S];         // slot number given to each subject (variable -> value)

void common(int a,int b){
    clash[a][b]=clash[b][a]=true;
}

// constraint check: subject s can't be in slot if a clashing subject is already there
bool ok(int s,int slot){
    for(int i=0;i<S;i++)
        if(ans[i]==slot && clash[s][i]) return false;
    return true;
}

bool backtrack(int s){
    if(s==S) return true;
    // domain = 12 slots. try them day-wise (D1S1, D2S1, D3S1, D1S2 ...)
    // so that exams get spread over the three days
    for(int k=0;k<DAYS*SLOTS;k++){
        int slot=(k%DAYS)*SLOTS + k/DAYS;
        if(ok(s,slot)){
            ans[s]=slot;
            if(backtrack(s+1)) return true;
            ans[s]=-1;   // undo
        }
    }
    return false;
}

int main(){
    common(0,4);   // AI - ML
    common(0,2);   // AI - DBMS
    common(1,3);   // CN - OS
    common(2,3);   // DBMS - OS
    common(1,4);   // CN - ML
    common(0,3);   // AI - OS

    for(int i=0;i<S;i++) ans[i]=-1;

    cout<<"Subjects with common students:\n";
    for(int i=0;i<S;i++)
        for(int j=i+1;j<S;j++)
            if(clash[i][j]) cout<<"  "<<sub[i]<<" & "<<sub[j]<<"\n";

    if(!backtrack(0)){
        cout<<"No valid timetable\n";
        return 0;
    }

    cout<<"\nExam Timetable\n";
    for(int d=0;d<DAYS;d++){
        cout<<"Day "<<d+1<<":\n";
        for(int t=0;t<SLOTS;t++){
            int slot=d*SLOTS+t;
            cout<<"  "<<setw(8)<<left<<slotTime[t]<<" : ";
            bool any=false;
            for(int i=0;i<S;i++)
                if(ans[i]==slot){
                    if(any) cout<<", ";
                    cout<<sub[i];
                    any=true;
                }
            if(!any) cout<<"-";
            cout<<"\n";
        }
    }
    return 0;
}
