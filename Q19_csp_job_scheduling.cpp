#include<bits/stdc++.h>
using namespace std;

struct Op{
    int job, mach, dur;
};

// operations are listed job by job in their required order
vector<Op> ops = {
    {0,0,3},{0,1,2},{0,2,2},    // Job 1 : M1 -> M2 -> M3
    {1,1,2},{1,0,1},{1,2,4},    // Job 2 : M2 -> M1 -> M3
    {2,0,2},{2,2,3}             // Job 3 : M1 -> M3
};
int n;
int startT[20];   // variables: start time of each operation
int H;            // latest finish time allowed

bool ok(int i,int t){
    if(t+ops[i].dur>H) return false;
    // precedence inside the job
    if(i>0 && ops[i-1].job==ops[i].job && startT[i-1]+ops[i-1].dur>t) return false;
    // same machine can't do two things at once
    for(int j=0;j<i;j++)
        if(ops[j].mach==ops[i].mach && t<startT[j]+ops[j].dur && startT[j]<t+ops[i].dur)
            return false;
    return true;
}

bool solve(int i){
    if(i==n) return true;
    for(int t=0;t<=H;t++){        // domain = possible start times
        if(ok(i,t)){
            startT[i]=t;
            if(solve(i+1)) return true;
        }
    }
    return false;
}

int main(){
    n=ops.size();
    // try smallest horizon first, so the first schedule found is also the shortest
    for(H=1;;H++)
        if(solve(0)) break;

    cout<<"Valid schedule found (makespan = "<<H<<")\n\n";
    cout<<"Job  Op  Machine  Start  End\n";
    for(int i=0;i<n;i++){
        int k=0;
        for(int j=0;j<i;j++) if(ops[j].job==ops[i].job) k++;
        cout<<"J"<<ops[i].job+1<<"   "<<k+1<<"   M"<<ops[i].mach+1<<"       "
            <<setw(2)<<startT[i]<<"    "<<setw(2)<<startT[i]+ops[i].dur<<"\n";
    }

    cout<<"\nGantt chart (number = job):\n";
    for(int m=0;m<3;m++){
        cout<<"M"<<m+1<<" | ";
        for(int t=0;t<H;t++){
            char c='.';
            for(int i=0;i<n;i++)
                if(ops[i].mach==m && startT[i]<=t && t<startT[i]+ops[i].dur) c='1'+ops[i].job;
            cout<<c<<" ";
        }
        cout<<"\n";
    }
    cout<<"     ";
    for(int t=0;t<H;t++) cout<<t%10<<" ";
    cout<<"\n";
    return 0;
}
