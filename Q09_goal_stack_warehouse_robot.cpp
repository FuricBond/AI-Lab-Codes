#include<bits/stdc++.h>
using namespace std;

struct Action{
    string name;
    vector<string> pre, add, del;
};

// one entry of the goal stack
struct Item{
    int type;              // 0 = single goal, 1 = AND of goals, 2 = action
    vector<string> g;
    int act;
};

vector<Action> acts;
set<string> state;
vector<Item> st;

bool holds(vector<string> &g){
    for(auto &p:g)
        if(!state.count(p)) return false;
    return true;
}

string itemText(Item &x){
    if(x.type==2) return "ACTION:"+acts[x.act].name;
    string s = (x.type==1) ? "AND(" : "";
    for(int i=0;i<x.g.size();i++){
        s+=x.g[i];
        if(i+1<x.g.size()) s+=", ";
    }
    if(x.type==1) s+=")";
    return s;
}

void pushGoals(vector<string> g){
    st.push_back({1,g,-1});
    for(auto &p:g) st.push_back({0,{p},-1});
}

void printState(){
    cout<<"   state: { ";
    for(auto &s:state) cout<<s<<" ";
    cout<<"}\n";
}

int main(){
    acts.push_back({"move_to_StorageA",
                    {"robot_at_loading"}, {"robot_at_A"}, {"robot_at_loading"}});
    acts.push_back({"move_to_LoadingArea",
                    {"robot_at_A"}, {"robot_at_loading"}, {"robot_at_A"}});
    acts.push_back({"pick_package",
                    {"robot_at_A","package_at_A","hand_empty"}, {"holding_package"}, {"package_at_A","hand_empty"}});
    acts.push_back({"place_on_vehicle",
                    {"robot_at_loading","holding_package"}, {"package_on_vehicle","hand_empty"}, {"holding_package"}});

    state={"robot_at_loading","package_at_A","hand_empty"};
    vector<string> goal={"package_on_vehicle"};

    cout<<"Initial state:\n"; printState();
    pushGoals(goal);

    vector<string> plan;
    int step=0;
    while(!st.empty()){
        step++;
        cout<<"\nStep "<<step<<"  stack (top first): ";
        for(int i=st.size()-1;i>=0;i--) cout<<"["<<itemText(st[i])<<"] ";
        cout<<"\n";

        Item top=st.back();
        st.pop_back();

        if(top.type==0){
            if(holds(top.g)){
                cout<<"   "<<top.g[0]<<" is already true -> pop\n";
                continue;
            }
            int k=-1;
            for(int i=0;i<acts.size();i++)
                if(find(acts[i].add.begin(),acts[i].add.end(),top.g[0])!=acts[i].add.end()){ k=i; break; }
            if(k==-1){
                cout<<"   no action gives "<<top.g[0]<<", planning failed\n";
                return 0;
            }
            cout<<"   "<<top.g[0]<<" not true -> push action "<<acts[k].name<<" and its preconditions\n";
            st.push_back({2,{},k});
            pushGoals(acts[k].pre);
        }
        else if(top.type==1){
            if(!holds(top.g)){
                cout<<"   some goal in AND got undone, push them again\n";
                pushGoals(top.g);
            }
            else cout<<"   all goals in AND are true -> pop\n";
        }
        else{
            Action &a=acts[top.act];
            for(auto &p:a.del) state.erase(p);
            for(auto &p:a.add) state.insert(p);
            plan.push_back(a.name);
            cout<<"   perform "<<a.name<<"\n";
            printState();
        }
    }

    cout<<"\nFinal plan:\n";
    for(int i=0;i<plan.size();i++) cout<<i+1<<". "<<plan[i]<<"\n";
    return 0;
}
