#include<bits/stdc++.h>
using namespace std;

const int NC=5, SLOTS=4, ROOMS=3;
string course[NC] ={"AI","CN","DBMS","OS","ML"};
char faculty[NC]  ={'A','B','A','C','B'};
int group_[NC]    ={1,1,2,2,3};
string roomName[ROOMS]={"Room 101","Room 102","Room 103"};

// a state = (slot, room) of the courses assigned so far
typedef vector<pair<int,int>> State;

bool valid(State &st,int k,int slot,int room){
    for(int i=0;i<st.size();i++){
        if(st[i].first!=slot) continue;
        if(st[i].second==room) return false;            // room already used
        if(faculty[i]==faculty[k]) return false;        // faculty busy
        if(group_[i]==group_[k]) return false;          // students busy
    }
    return true;
}

int main(){
    // depth first search over the state space using a stack
    stack<State> st;
    st.push(State());
    int explored=0;
    State goal;
    bool found=false;

    while(!st.empty()){
        State cur=st.top(); st.pop();
        explored++;
        if(cur.size()==NC){      // goal test: every course placed
            goal=cur;
            found=true;
            break;
        }
        int k=cur.size();        // next course to place
        for(int s=SLOTS-1;s>=0;s--)
            for(int r=ROOMS-1;r>=0;r--)
                if(valid(cur,k,s,r)){
                    State nxt=cur;
                    nxt.push_back({s,r});
                    st.push(nxt);
                }
    }

    if(!found){
        cout<<"No valid timetable\n";
        return 0;
    }

    cout<<"Valid timetable found after exploring "<<explored<<" states\n\n";
    cout<<"Course  Faculty  Group  Slot  Room\n";
    for(int i=0;i<NC;i++)
        cout<<setw(6)<<left<<course[i]<<"  "<<faculty[i]<<"        "<<group_[i]<<"      "
            <<goal[i].first+1<<"     "<<roomName[goal[i].second]<<"\n";

    cout<<"\n          ";
    for(int r=0;r<ROOMS;r++) cout<<setw(10)<<roomName[r];
    cout<<"\n";
    for(int s=0;s<SLOTS;s++){
        cout<<"Slot "<<s+1<<"    ";
        for(int r=0;r<ROOMS;r++){
            string c="-";
            for(int i=0;i<NC;i++) if(goal[i].first==s && goal[i].second==r) c=course[i];
            cout<<setw(10)<<c;
        }
        cout<<"\n";
    }
    return 0;
}
