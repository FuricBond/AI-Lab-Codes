#include<bits/stdc++.h>
using namespace std;

struct Flight{
    string code, route, type;
    int st, en;     // hours
};

struct Crew{
    string name;
    vector<string> quals;   // aircraft types they are trained for
    int from, to;           // available time
    int maxHours;           // duty hour limit
};

vector<Flight> fl = {
    {"AI101","DEL-BOM","A320",6,8},
    {"AI202","BOM-BLR","B737",7,9},
    {"AI303","BLR-HYD","A320",9,11},
    {"AI404","HYD-DEL","B737",10,13},
    {"AI505","DEL-GOI","A320",12,14},
    {"AI606","GOI-DEL","A320",15,17}
};

vector<Crew> pilot = {
    {"Capt. Arjun",{"A320"},5,18,6},
    {"Capt. Meera",{"A320","B737"},6,20,8},
    {"Capt. Ravi",{"B737"},6,14,5}
};

vector<Crew> cabin = {
    {"Sana",{"A320","B737"},5,14,6},
    {"Kiran",{"A320"},8,20,7},
    {"Dev",{"A320","B737"},6,18,8}
};

vector<pair<int,int>> dom[10];   // domain of each flight: (pilot, cabin crew)
pair<int,int> ans[10];
int pHours[10], cHours[10];

bool canDo(Crew &c,Flight &f){
    bool q = find(c.quals.begin(),c.quals.end(),f.type)!=c.quals.end();
    return q && c.from<=f.st && f.en<=c.to;
}

bool overlap(Flight &a,Flight &b){
    return a.st<b.en && b.st<a.en;
}

bool okay(int i,int p,int c){
    int dur=fl[i].en-fl[i].st;
    if(pHours[p]+dur>pilot[p].maxHours) return false;
    if(cHours[c]+dur>cabin[c].maxHours) return false;
    for(int j=0;j<i;j++){
        if(!overlap(fl[i],fl[j])) continue;
        if(ans[j].first==p || ans[j].second==c) return false;   // same person on two flights at once
    }
    return true;
}

bool solve(int i){
    if(i==fl.size()) return true;
    int dur=fl[i].en-fl[i].st;
    for(auto pc:dom[i]){
        int p=pc.first, c=pc.second;
        if(!okay(i,p,c)) continue;
        ans[i]=pc;
        pHours[p]+=dur; cHours[c]+=dur;
        if(solve(i+1)) return true;
        pHours[p]-=dur; cHours[c]-=dur;
    }
    return false;
}

int main(){
    // build domains
    for(int i=0;i<fl.size();i++){
        for(int p=0;p<pilot.size();p++)
            for(int c=0;c<cabin.size();c++)
                if(canDo(pilot[p],fl[i]) && canDo(cabin[c],fl[i]))
                    dom[i].push_back({p,c});
        cout<<fl[i].code<<" ("<<fl[i].type<<", "<<fl[i].st<<":00-"<<fl[i].en<<":00) has "
            <<dom[i].size()<<" eligible crew pairs\n";
    }

    if(!solve(0)){
        cout<<"\nNo valid crew assignment\n";
        return 0;
    }

    cout<<"\nCrew Assignment:\n";
    for(int i=0;i<fl.size();i++){
        cout<<"  "<<fl[i].code<<" "<<fl[i].route<<"  "<<setw(2)<<fl[i].st<<"-"<<setw(2)<<fl[i].en
            <<"  Pilot: "<<setw(12)<<left<<pilot[ans[i].first].name
            <<" Cabin: "<<cabin[ans[i].second].name<<right<<"\n";
    }
    cout<<"\nDuty hours used:\n";
    for(int p=0;p<pilot.size();p++)
        cout<<"  "<<pilot[p].name<<" : "<<pHours[p]<<"/"<<pilot[p].maxHours<<"\n";
    for(int c=0;c<cabin.size();c++)
        cout<<"  "<<cabin[c].name<<" : "<<cHours[c]<<"/"<<cabin[c].maxHours<<"\n";
    return 0;
}
