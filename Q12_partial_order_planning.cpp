#include<bits/stdc++.h>
using namespace std;

struct Op{
    string name;
    vector<string> pre, add, del;
};

struct Link{
    int from;
    string p;
    int to;
};

vector<Op> lib;                  // actions available
vector<Op> steps;                // steps in plan, 0 = Start, 1 = Finish
vector<pair<int,int>> order;     // (a,b) means a must happen before b
vector<Link> links;              // causal links

bool has(vector<string> &v,string p){
    return find(v.begin(),v.end(),p)!=v.end();
}

// true if a comes before b using the ordering constraints
bool before(int a,int b){
    if(a==b) return true;
    vector<bool> vis(steps.size(),false);
    stack<int> s;
    s.push(a);
    while(!s.empty()){
        int u=s.top(); s.pop();
        if(u==b) return true;
        if(vis[u]) continue;
        vis[u]=true;
        for(auto &o:order) if(o.first==u) s.push(o.second);
    }
    return false;
}

void addOrder(int a,int b){
    for(auto &o:order) if(o.first==a && o.second==b) return;
    order.push_back({a,b});
}

int main(){
    steps.push_back({"Start",{},{"budget_approved","advance_funds"},{}});
    steps.push_back({"Finish",{"event_ready"},{},{}});
    addOrder(0,1);

    lib.push_back({"BookVenue",{"budget_approved","advance_funds"},{"venue_booked"},{"advance_funds"}});
    lib.push_back({"ConfirmSpeaker",{"advance_funds"},{"speaker_confirmed"},{}});
    lib.push_back({"SendInvitations",{"venue_booked","speaker_confirmed"},{"invitations_sent"},{}});
    lib.push_back({"InstallEquipment",{"venue_booked"},{"equipment_ready"},{}});
    lib.push_back({"FinalPreparation",{"invitations_sent","equipment_ready"},{"event_ready"},{}});

    // open preconditions: (step that needs it, condition)
    queue<pair<int,string>> agenda;
    agenda.push({1,"event_ready"});

    cout<<"--- Building the plan ---\n";
    while(!agenda.empty()){
        int need=agenda.front().first;
        string p=agenda.front().second;
        agenda.pop();

        int by=-1;
        // try a step already in the plan
        for(int i=0;i<steps.size();i++)
            if(i!=need && has(steps[i].add,p) && !before(need,i)){ by=i; break; }

        if(by==-1){
            for(auto &op:lib)
                if(has(op.add,p)){
                    steps.push_back(op);
                    by=steps.size()-1;
                    addOrder(0,by);
                    addOrder(by,1);
                    for(auto &q:op.pre) agenda.push({by,q});
                    cout<<"Add step "<<op.name<<" for '"<<p<<"'\n";
                    break;
                }
        }
        else cout<<"Use existing step "<<steps[by].name<<" for '"<<p<<"'\n";

        addOrder(by,need);
        links.push_back({by,p,need});
    }

    // threat check: step c deletes p while link from->to protects p
    cout<<"\n--- Checking threats ---\n";
    bool anyThreat=false;
    for(auto &l:links)
        for(int c=0;c<steps.size();c++){
            if(c==l.from || c==l.to) continue;
            if(!has(steps[c].del,l.p)) continue;
            if(before(c,l.from) || before(l.to,c)) continue;   // already safe
            anyThreat=true;
            cout<<steps[c].name<<" deletes '"<<l.p<<"' needed by "<<steps[l.to].name<<"\n";
            if(!before(c,l.to)){
                addOrder(l.to,c);   // promotion
                cout<<"  fixed by promotion: "<<steps[l.to].name<<" before "<<steps[c].name<<"\n";
            }
            else{
                addOrder(c,l.from); // demotion
                cout<<"  fixed by demotion: "<<steps[c].name<<" before "<<steps[l.from].name<<"\n";
            }
        }
    if(!anyThreat) cout<<"No threats\n";

    cout<<"\nCausal links:\n";
    for(auto &l:links)
        cout<<"  "<<steps[l.from].name<<" --("<<l.p<<")--> "<<steps[l.to].name<<"\n";

    cout<<"\nOrdering constraints:\n";
    for(auto &o:order)
        if(o.first!=0 && o.second!=1)
            cout<<"  "<<steps[o.first].name<<" < "<<steps[o.second].name<<"\n";

    // longest distance from Start gives the stage of each step
    int n=steps.size();
    vector<int> level(n,0), indeg(n,0);
    for(auto &o:order) indeg[o.second]++;
    queue<int> q;
    for(int i=0;i<n;i++) if(indeg[i]==0) q.push(i);
    vector<int> topo;
    while(!q.empty()){
        int u=q.front(); q.pop();
        topo.push_back(u);
        for(auto &o:order)
            if(o.first==u){
                level[o.second]=max(level[o.second],level[u]+1);
                if(--indeg[o.second]==0) q.push(o.second);
            }
    }

    cout<<"\nPartial order plan (steps in same stage can be done in parallel):\n";
    int maxL=level[1];
    for(int L=1;L<maxL;L++){
        cout<<"  Stage "<<L<<": ";
        for(int i=2;i<n;i++) if(level[i]==L) cout<<steps[i].name<<"  ";
        cout<<"\n";
    }

    cout<<"\nOne valid execution order:\n  ";
    for(int i=0;i<topo.size();i++){
        cout<<steps[topo[i]].name;
        if(i+1<topo.size()) cout<<" -> ";
    }
    cout<<"\n";
    return 0;
}
