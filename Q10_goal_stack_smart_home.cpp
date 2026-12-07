#include<bits/stdc++.h>
using namespace std;

struct Action{
    string name;
    vector<string> pre, add, del;
};

struct Item{
    int type;              // 0 goal, 1 AND of goals, 2 action
    vector<string> g;
    int act;
};

vector<Action> acts;
set<string> state;
vector<Item> st;

bool holds(vector<string> &g){
    for(auto &p:g) if(!state.count(p)) return false;
    return true;
}

void pushGoals(vector<string> g){
    st.push_back({1,g,-1});
    for(int i=g.size()-1;i>=0;i--) st.push_back({0,{g[i]},-1});
}

void showStack(){
    cout<<"   stack: ";
    for(int i=st.size()-1;i>=0;i--){
        if(st[i].type==2) cout<<"[do "<<acts[st[i].act].name<<"] ";
        else if(st[i].type==0) cout<<"["<<st[i].g[0]<<"] ";
        else cout<<"[AND of "<<st[i].g.size()<<"] ";
    }
    cout<<"\n";
}

int findAction(string goal){
    for(int i=0;i<acts.size();i++)
        for(auto &p:acts[i].add)
            if(p==goal) return i;
    return -1;
}

int main(){
    acts.push_back({"switch_on_main_power", {}, {"power_on"}, {"power_off"}});
    acts.push_back({"turn_on_lights", {"power_on"}, {"lights_on"}, {"lights_off"}});
    acts.push_back({"close_windows", {}, {"windows_closed"}, {"windows_open"}});
    acts.push_back({"turn_on_AC", {"power_on","windows_closed"}, {"ac_on"}, {"ac_off"}});
    acts.push_back({"disarm_alarm", {"power_on"}, {"alarm_off"}, {"alarm_on"}});
    acts.push_back({"unlock_main_door", {"alarm_off"}, {"door_unlocked"}, {"door_locked"}});
    acts.push_back({"open_curtains", {"power_on"}, {"curtains_open"}, {"curtains_closed"}});

    state={"power_off","lights_off","ac_off","windows_open","alarm_on","door_locked","curtains_closed"};
    vector<string> goal={"lights_on","ac_on","door_unlocked","curtains_open"};

    pushGoals(goal);
    vector<string> plan;

    while(!st.empty()){
        showStack();
        Item top=st.back();
        st.pop_back();

        if(top.type==0){
            if(holds(top.g)) continue;
            int k=findAction(top.g[0]);
            if(k==-1){ cout<<"Cannot achieve "<<top.g[0]<<"\n"; return 0; }
            cout<<"   need "<<top.g[0]<<" -> use "<<acts[k].name<<"\n";
            st.push_back({2,{},k});
            pushGoals(acts[k].pre);
        }
        else if(top.type==1){
            if(!holds(top.g)) pushGoals(top.g);
        }
        else{
            Action &a=acts[top.act];
            for(auto &p:a.del) state.erase(p);
            for(auto &p:a.add) state.insert(p);
            plan.push_back(a.name);
            cout<<"   >> executed "<<a.name<<"\n";
        }
    }

    cout<<"\nPlan to prepare the house:\n";
    for(int i=0;i<plan.size();i++) cout<<"  "<<i+1<<". "<<plan[i]<<"\n";

    cout<<"\nFinal state: ";
    for(auto &s:state) cout<<s<<"  ";
    cout<<"\n";
    return 0;
}
