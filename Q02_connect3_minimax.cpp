#include<bits/stdc++.h>
using namespace std;

char b[4][4];
const int MAXD=8;   // how many moves the AI looks ahead

void show(){
    cout<<"\n  1 2 3 4\n";
    for(int i=0;i<4;i++){
        cout<<" |";
        for(int j=0;j<4;j++) cout<<b[i][j]<<"|";
        cout<<"\n";
    }
    cout<<"\n";
}

char winner(){
    int dr[4]={0,1,1,1};
    int dc[4]={1,0,1,-1};
    for(int i=0;i<4;i++)
        for(int j=0;j<4;j++){
            if(b[i][j]=='.') continue;
            for(int d=0;d<4;d++){
                int r1=i+dr[d], c1=j+dc[d];
                int r2=i+2*dr[d], c2=j+2*dc[d];
                if(r2<0 || r2>3 || c2<0 || c2>3) continue;
                if(b[r1][c1]==b[i][j] && b[r2][c2]==b[i][j]) return b[i][j];
            }
        }
    return ' ';
}

bool full(){
    for(int j=0;j<4;j++)
        if(b[0][j]=='.') return false;
    return true;
}

// piece falls to the lowest empty row, returns that row (-1 if column full)
int drop(int c,char p){
    for(int r=3;r>=0;r--)
        if(b[r][c]=='.'){
            b[r][c]=p;
            return r;
        }
    return -1;
}

// X is MAX player, O is MIN player
int minimax(int depth,bool maxTurn){
    char w=winner();
    if(w=='X') return 100-depth;
    if(w=='O') return depth-100;
    if(full() || depth==MAXD) return 0;

    int best = maxTurn ? -1000 : 1000;
    for(int c=0;c<4;c++){
        int r=drop(c, maxTurn ? 'X' : 'O');
        if(r==-1) continue;
        int val=minimax(depth+1,!maxTurn);
        b[r][c]='.';   // undo
        if(maxTurn) best=max(best,val);
        else best=min(best,val);
    }
    return best;
}

int aiMove(char ai){
    int bestCol=-1;
    int bestVal = (ai=='X') ? -1000 : 1000;
    for(int c=0;c<4;c++){
        int r=drop(c,ai);
        if(r==-1) continue;
        int val=minimax(1, ai=='O');   // next turn belongs to the other player
        b[r][c]='.';
        cout<<"   column "<<c+1<<" -> score "<<val<<"\n";
        if((ai=='X' && val>bestVal) || (ai=='O' && val<bestVal)){
            bestVal=val;
            bestCol=c;
        }
    }
    return bestCol;
}

int main(){
    for(int i=0;i<4;i++)
        for(int j=0;j<4;j++) b[i][j]='.';

    char human, ai;
    cout<<"CONNECT-3 (4x4)  -  get 3 in a row to win\n";
    cout<<"X is MAX and moves first, O is MIN\n";
    cout<<"Do you want to play as X or O? ";
    cin>>human;
    human=toupper(human);
    if(human!='X') human='O';
    ai = (human=='X') ? 'O' : 'X';

    char turn='X';
    show();
    while(true){
        if(turn==human){
            int c;
            cout<<"Your move (column 1-4): ";
            if(!(cin>>c)) return 0;
            if(c<1 || c>4 || b[0][c-1]!='.'){
                cout<<"Invalid move, try again\n";
                continue;
            }
            drop(c-1,human);
        }
        else{
            cout<<"AI ("<<ai<<") is thinking...\n";
            int c=aiMove(ai);
            drop(c,ai);
            cout<<"AI dropped in column "<<c+1<<"\n";
        }
        show();

        char w=winner();
        if(w!=' '){
            if(w==human) cout<<"You win!\n";
            else cout<<"AI wins!\n";
            break;
        }
        if(full()){
            cout<<"It's a draw\n";
            break;
        }
        turn = (turn=='X') ? 'O' : 'X';
    }
    return 0;
}
