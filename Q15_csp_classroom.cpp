#include<bits/stdc++.h>
using namespace std;

// 6 courses run in the same morning session (9 AM - 12 PM).
// A room can't be given to two courses whose lecture timings overlap.
const int NC=6, NR=5;

string course[NC]={"AI","CN","DBMS","OS","ML","SE"};
int strength[NC]  ={55,70,35,100,25,45};
int startT[NC]    ={9,9,10,9,11,10};
int endT[NC]      ={11,10,12,11,12,11};

string room[NR]={"R101","R102","R201","Lab-1","Seminar Hall"};
int cap[NR]    ={40,60,80,30,120};

vector<int> domain[NC];
int ans[NC];

bool overlap(int a,int b){
    return startT[a]<endT[b] && startT[b]<endT[a];
}

bool consistent(int c,int r){
    for(int i=0;i<NC;i++)
        if(ans[i]==r && overlap(i,c)) return false;   // same room at same time
    return true;
}

bool solve(int c){
    if(c==NC) return true;
    for(int r:domain[c]){
        if(consistent(c,r)){
            ans[c]=r;
            if(solve(c+1)) return true;
            ans[c]=-1;
        }
    }
    return false;
}

int main(){
    // domain = rooms which have enough seats
    for(int c=0;c<NC;c++){
        ans[c]=-1;
        for(int r=0;r<NR;r++)
            if(cap[r]>=strength[c]) domain[c].push_back(r);
    }

    cout<<"Domains (rooms with enough capacity):\n";
    for(int c=0;c<NC;c++){
        cout<<"  "<<course[c]<<" ("<<strength[c]<<" students, "<<startT[c]<<"-"<<endT[c]<<") : ";
        for(int r:domain[c]) cout<<room[r]<<" ";
        cout<<"\n";
    }

    if(!solve(0)){
        cout<<"\nNo valid allocation possible\n";
        return 0;
    }

    cout<<"\nClassroom allocation:\n";
    cout<<left<<setw(8)<<"Course"<<setw(10)<<"Students"<<setw(10)<<"Time"<<setw(15)<<"Room"<<"Capacity\n";
    for(int c=0;c<NC;c++){
        string tm=to_string(startT[c])+"-"+to_string(endT[c]);
        cout<<left<<setw(8)<<course[c]<<setw(10)<<strength[c]<<setw(10)<<tm
            <<setw(15)<<room[ans[c]]<<cap[ans[c]]<<"\n";
    }
    return 0;
}
