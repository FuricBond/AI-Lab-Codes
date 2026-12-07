#include<bits/stdc++.h>
using namespace std;

char b[10];   // cells 1..9
char human='X', ai='O';
int lines[8][3]={{1,2,3},{4,5,6},{7,8,9},{1,4,7},{2,5,8},{3,6,9},{1,5,9},{3,5,7}};

void show(){
    cout<<"\n";
    for(int i=1;i<=9;i++){
        if(b[i]==' ') cout<<" "<<i<<" ";
        else cout<<" "<<b[i]<<" ";
        if(i%3!=0) cout<<"|";
        else if(i!=9) cout<<"\n---+---+---\n";
    }
    cout<<"\n\n";
}

char winner(){
    for(int i=0;i<8;i++){
        int x=lines[i][0], y=lines[i][1], z=lines[i][2];
        if(b[x]!=' ' && b[x]==b[y] && b[y]==b[z]) return b[x];
    }
    return ' ';
}

bool full(){
    for(int i=1;i<=9;i++) if(b[i]==' ') return false;
    return true;
}

// AI is the maximizer, human is the minimizer
int minimax(bool aiTurn,int depth){
    char w=winner();
    if(w==ai) return 10-depth;
    if(w==human) return depth-10;
    if(full()) return 0;

    int best = aiTurn ? -100 : 100;
    for(int i=1;i<=9;i++){
        if(b[i]!=' ') continue;
        b[i] = aiTurn ? ai : human;
        int score=minimax(!aiTurn,depth+1);
        b[i]=' ';
        if(aiTurn) best=max(best,score);
        else best=min(best,score);
    }
    return best;
}

int bestMove(){
    int move=-1, bestScore=-100;
    for(int i=1;i<=9;i++){
        if(b[i]!=' ') continue;
        b[i]=ai;
        int score=minimax(false,1);
        b[i]=' ';
        if(score>bestScore){
            bestScore=score;
            move=i;
        }
    }
    return move;
}

int main(){
    for(int i=1;i<=9;i++) b[i]=' ';
    char ch;
    cout<<"Tic Tac Toe - you are X, AI is O\n";
    cout<<"Do you want to play first? (y/n): ";
    cin>>ch;
    bool humanTurn = (ch=='y' || ch=='Y');

    show();
    while(winner()==' ' && !full()){
        if(humanTurn){
            int pos;
            cout<<"Enter cell (1-9): ";
            if(!(cin>>pos)) return 0;
            if(pos<1 || pos>9 || b[pos]!=' '){
                cout<<"Cell not available\n";
                continue;
            }
            b[pos]=human;
        }
        else{
            int pos=bestMove();
            b[pos]=ai;
            cout<<"AI plays at "<<pos<<"\n";
        }
        show();
        humanTurn=!humanTurn;
    }

    char w=winner();
    if(w==ai) cout<<"AI wins!\n";
    else if(w==human) cout<<"You win!\n";
    else cout<<"Draw!\n";
    return 0;
}
