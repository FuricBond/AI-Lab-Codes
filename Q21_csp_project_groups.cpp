#include<bits/stdc++.h>
using namespace std;

const int NS=8, NP=4;

string stu[NS]={"Aman","Riya","Kabir","Neha","Ishaan","Pooja","Vikram","Sneha"};
vector<string> skill[NS]={
    {"C++","ML"}, {"Web","UI"}, {"DB","Web"}, {"ML","Python"},
    {"Networks","C++"}, {"UI","Testing"}, {"Python","DB"}, {"Testing","Networks"}
};

string project[NP]={"Chatbot","E-commerce Site","Network Monitor","Recommender System"};
vector<string> needs[NP]={
    {"ML","Python","Web"},
    {"Web","DB","UI"},
    {"Networks","C++","Testing"},
    {"ML","DB","Python"}
};

vector<pair<int,int>> dom[NP];   // eligible groups (2 students) for each project
pair<int,int> ans[NP];
bool used[NS];

bool hasSkill(int s,string k){
    for(auto &x:skill[s]) if(x==k) return true;
    return false;
}

bool covers(int a,int b,int p){
    for(auto &k:needs[p])
        if(!hasSkill(a,k) && !hasSkill(b,k)) return false;
    return true;
}

bool solve(int p){
    if(p==NP) return true;
    for(auto g:dom[p]){
        if(used[g.first] || used[g.second]) continue;   // student already in a project
        used[g.first]=used[g.second]=true;
        ans[p]=g;
        if(solve(p+1)) return true;
        used[g.first]=used[g.second]=false;
    }
    return false;
}

int main(){
    for(int p=0;p<NP;p++){
        for(int a=0;a<NS;a++)
            for(int b=a+1;b<NS;b++)
                if(covers(a,b,p)) dom[p].push_back({a,b});

        cout<<project[p]<<" needs {";
        for(auto &k:needs[p]) cout<<k<<" ";
        cout<<"}  eligible groups: ";
        for(auto g:dom[p]) cout<<"("<<stu[g.first]<<","<<stu[g.second]<<") ";
        cout<<"\n";
    }

    if(!solve(0)){
        cout<<"\nNo valid allocation\n";
        return 0;
    }

    cout<<"\nProject Allocation:\n";
    for(int p=0;p<NP;p++){
        int a=ans[p].first, b=ans[p].second;
        cout<<"  "<<setw(20)<<left<<project[p]<<": "<<stu[a]<<" (";
        for(auto &k:skill[a]) cout<<k<<" ";
        cout<<") + "<<stu[b]<<" (";
        for(auto &k:skill[b]) cout<<k<<" ";
        cout<<")\n";
    }
    return 0;
}
