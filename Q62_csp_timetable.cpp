#include<bits/stdc++.h>
using namespace std;

const int NC=5, SLOTS=4, ROOMS=3;
string course[NC] ={"AI","CN","DBMS","OS","ML"};
char faculty[NC]  ={'A','B','A','C','B'};
int group_[NC]    ={1,1,2,2,3};

// variable = course, value = (slot, room)
typedef vector<pair<int,int>> Domain;
pair<int,int> ans[NC];
bool assigned[NC];
int backtracks=0;

// two courses clash if same teacher or same student group
bool clash(int a,int b){
    return faculty[a]==faculty[b] || group_[a]==group_[b];
}

bool solve(vector<Domain> dom){
    // MRV: choose unassigned course with the smallest domain
    int v=-1;
    for(int i=0;i<NC;i++)
        if(!assigned[i] && (v==-1 || dom[i].size()<dom[v].size())) v=i;
    if(v==-1) return true;   // all assigned

    for(auto val:dom[v]){
        ans[v]=val;
        assigned[v]=true;

        // forward checking: remove values that are no longer allowed
        vector<Domain> nd=dom;
        bool empty=false;
        for(int u=0;u<NC;u++){
            if(assigned[u]) continue;
            Domain keep;
            for(auto x:nd[u]){
                if(x==val) continue;                                  // same slot and room
                if(x.first==val.first && clash(u,v)) continue;        // same slot, clashing course
                keep.push_back(x);
            }
            nd[u]=keep;
            if(keep.empty()) empty=true;
        }
        if(!empty && solve(nd)) return true;
        assigned[v]=false;
        backtracks++;
    }
    return false;
}

int main(){
    vector<Domain> dom(NC);
    for(int i=0;i<NC;i++)
        for(int s=0;s<SLOTS;s++)
            for(int r=0;r<ROOMS;r++) dom[i].push_back({s,r});

    cout<<"Variables: ";
    for(int i=0;i<NC;i++) cout<<course[i]<<" ";
    cout<<"\nDomain of each: "<<SLOTS<<" slots x "<<ROOMS<<" rooms = "<<SLOTS*ROOMS<<" values\n";
    cout<<"Constraints: same faculty / same group -> different slot, one course per room per slot\n\n";

    if(!solve(dom)){
        cout<<"No valid timetable\n";
        return 0;
    }

    cout<<"Timetable (backtracks = "<<backtracks<<"):\n";
    cout<<"Course  Faculty  Group  Slot  Room\n";
    for(int i=0;i<NC;i++)
        cout<<setw(6)<<left<<course[i]<<"  "<<faculty[i]<<"        "<<group_[i]<<"      "
            <<ans[i].first+1<<"     R"<<ans[i].second+1<<"\n";

    cout<<"\nSlot-wise view:\n";
    for(int s=0;s<SLOTS;s++){
        cout<<"  Slot "<<s+1<<": ";
        for(int i=0;i<NC;i++)
            if(ans[i].first==s) cout<<course[i]<<"(R"<<ans[i].second+1<<") ";
        cout<<"\n";
    }
    return 0;
}
