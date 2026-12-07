#include<bits/stdc++.h>
using namespace std;

struct Action{
    string name;
    vector<string> pre, add, del;
};

struct Item{
    int type;       // 0 goal, 1 AND goal, 2 action
    vector<string> g;
    int act;
};

vector<Action> acts;
set<string> state;
vector<Item> st;

bool holds(vector<string> &g){
    for(auto &p:g) if(state.find(p)==state.end()) return false;
    return true;
}

void pushGoals(vector<string> g){
    st.push_back({1,g,-1});
    for(auto &p:g) st.push_back({0,{p},-1});
}

void printStack(){
    cout<<"Stack: ";
    for(int i=st.size()-1;i>=0;i--){
        if(st[i].type==0) cout<<"["<<st[i].g[0]<<"] ";
        else if(st[i].type==1){
            cout<<"[";
            for(int j=0;j<st[i].g.size();j++) cout<<st[i].g[j]<<(j+1<st[i].g.size()?" ^ ":"");
            cout<<"] ";
        }
        else cout<<"["<<acts[st[i].act].name<<"] ";
    }
    cout<<"\n";
}

int main(){
    acts.push_back({"Registration", {"patient_arrived"}, {"registered"}, {}});
    acts.push_back({"MedicalExamination", {"registered","doctor_free"}, {"examined"}, {}});
    acts.push_back({"BedAllocation", {"examined","bed_free"}, {"bed_allocated"}, {"bed_free"}});
    acts.push_back({"AdmissionConfirmation", {"registered","examined","bed_allocated"}, {"admitted"}, {}});

    state={"patient_arrived","doctor_free","bed_free"};
    vector<string> goal={"admitted"};

    pushGoals(goal);
    vector<string> plan;

    while(!st.empty()){
        printStack();
        Item top=st.back();
        st.pop_back();

        if(top.type==0){
            if(holds(top.g)){
                cout<<"  -> "<<top.g[0]<<" already satisfied\n";
                continue;
            }
            int k=-1;
            for(int i=0;i<acts.size() && k==-1;i++)
                for(auto &p:acts[i].add)
                    if(p==top.g[0]) k=i;
            cout<<"  -> to get "<<top.g[0]<<" we need action "<<acts[k].name<<"\n";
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
            cout<<"  -> doing "<<a.name<<"\n";
        }
    }

    cout<<"\nValid sequence of activities:\n";
    for(int i=0;i<plan.size();i++){
        cout<<plan[i];
        if(i+1<plan.size()) cout<<" -> ";
    }
    cout<<"\n";
    return 0;
}
