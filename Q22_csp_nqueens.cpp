#include<bits/stdc++.h>
using namespace std;

// variables = rows, domain = columns 0..n-1
// constraint = no two queens in same column or diagonal
int n;
int col[20];
int solutions=0;
bool printed=false;

bool safe(int r,int c){
    for(int i=0;i<r;i++){
        if(col[i]==c) return false;
        if(abs(col[i]-c)==abs(i-r)) return false;
    }
    return true;
}

void printBoard(){
    for(int i=0;i<n;i++){
        for(int j=0;j<n;j++) cout<<(col[i]==j ? "Q " : ". ");
        cout<<"\n";
    }
}

void solve(int r){
    if(r==n){
        solutions++;
        if(!printed){
            cout<<"First solution:\n";
            printBoard();
            cout<<"Queen positions (row,col): ";
            for(int i=0;i<n;i++) cout<<"("<<i+1<<","<<col[i]+1<<") ";
            cout<<"\n";
            printed=true;
        }
        return;
    }
    for(int c=0;c<n;c++){
        if(safe(r,c)){
            col[r]=c;
            solve(r+1);
        }
    }
}

int main(){
    cout<<"Enter N: ";
    cin>>n;
    if(n<1 || n>14){
        cout<<"Please enter N between 1 and 14\n";
        return 0;
    }
    solve(0);
    if(solutions==0) cout<<"No solution for N = "<<n<<"\n";
    else cout<<"\nTotal solutions for N = "<<n<<" : "<<solutions<<"\n";
    return 0;
}
